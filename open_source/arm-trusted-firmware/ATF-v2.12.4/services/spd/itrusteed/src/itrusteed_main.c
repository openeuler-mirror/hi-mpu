/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: itrusteed main && smc handler
 * Author: MPU Team
 */
#include <errno.h>
#include <assert.h>
#include <arch_helpers.h>
#include <bl31.h>
#include <bl_common.h>
#include <context.h>
#include <context_mgmt.h>
#include <platform.h>
#include <runtime_svc.h>
#include "itrustee.h"
#include "itrusteed_common.h"
#include "itrusteed_private.h"
#include "set_teeos_cfg.h"
#include "img_load.h"
/*
 * This function is the handler registered for S-EL1 interrupts by the ITRUSTEED
 * It validates the interrupt and upon success arranges entry into the ITRUSTEE
 * at 'itrustee_sel1_intr_entry()' for handling the interrupt.
 */
static uint64_t itrusteed_sel1_interrupt_handler(uint32_t id,
						 uint32_t flags,
						 void *handle,
						 void *cookie)
{
	uint32_t linear_id;
	itrustee_context_t *itrustee_ctx = NULL;

	/* Check the security state when the exception was generated */
	assert(get_interrupt_src_ss(flags) == NON_SECURE);

	/* Sanity check the pointer to this cpu's context */
	assert(handle == cm_get_context(NON_SECURE));

	/* Save the non-secure context before entering the ITRUSTEE */
	cm_el1_sysregs_context_save(NON_SECURE);
	fpregs_context_save(get_fpregs_ctx(cm_get_context(NON_SECURE)));

	/* Get a reference to this cpu's ITRUSTEE context */
	linear_id = plat_my_core_pos();
	itrustee_ctx = get_itrusteed_sp_context(linear_id);
	assert(itrustee_ctx != NULL);
	assert(&itrustee_ctx->cpu_ctx == cm_get_context(SECURE));

	/*
	 * Determine if the itrustee was previously preempted. Its last known
	 * context has to be preserved in this case.
	 * The itrustee should return control to the itrusteeD after handling
	 * this S-EL1 interrupt. Preserve essential EL3 context to allow entry
	 * into the itrustee at the S-EL1 interrupt entry point using the
	 * 'cpu_context' structure. There is no need to save the secure system
	 * register context since the itrustee is supposed to preserve it
	 * during S-EL1 interrupt handling.
	 */
	if (get_yield_smc_active_flag(itrustee_ctx->state) == SMC_ACTIVE) {
		itrustee_ctx->saved_spsr_el3 = (uint32_t)SMC_GET_EL3(&itrustee_ctx->cpu_ctx, CTX_SPSR_EL3);
		itrustee_ctx->saved_elr_el3 = SMC_GET_EL3(&itrustee_ctx->cpu_ctx, CTX_ELR_EL3);
	}

	cm_el1_sysregs_context_restore(SECURE);
	fpregs_context_restore(get_fpregs_ctx(cm_get_context(SECURE)));
	itrustee_vectors_t* itrustee_vectors_tmp = get_itrustee_vectors_t();
	assert(itrustee_vectors_tmp != NULL);
	cm_set_elr_spsr_el3(SECURE, (uintptr_t)&itrustee_vectors_tmp->sel1_intr_entry,
			    SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS));

	cm_set_next_eret_context(SECURE);
	/*
	 * Tell the ITRUSTEE that it has to handle a S-EL1 interrupt
	 * synchronously. Also the instruction in normal world where the interrupt
	 * was generated is passed for debugging purposes. It is safe to retrieve
	 * this address from ELR_EL3 as the secure context will not take effect
	 * until el3_exit().
	 */
	SMC_RET2((uintptr_t)&itrustee_ctx->cpu_ctx,
		 ITRUSTEE_HANDLE_SEL1_INTR_AND_RETURN, read_elr_el3());
}

#define ITRUSTEE_START_ADDR 0xd600000
#define ITRUSTEE_IMG_ADDR 0xd600000
static int32_t set_teeos_cfg(void)
{
    int32_t ret, i;
    struct gic_config_t gic_v3;

    gic_v3.version = GIC_V3_VERSION;
    gic_v3.v3.dist.start = 0xC1000000;
    gic_v3.v3.dist.end = 0xC1000000 + 0x10000;
    gic_v3.v3.redist_num = 8;
    gic_v3.v3.redist_stride = 0x40000;
    for (i = 0; i < 8; i++) { // 8: core num
        gic_v3.v3.redist[i].start = 0xC1100000 + i*0x40000;
        gic_v3.v3.redist[i].end = 0xC1100000 + (i+1)*0x40000;
    }

    ret = set_teeos_mem(ITRUSTEE_START_ADDR, 0x1c00000);
    if (ret != 0) {
        ERROR("set teeos mem failed\n");
        return ret;
    }

    set_teeos_uart(0xFA510000, UART_DISABLE_FLAG | PL011_TYPE);
    set_random(123456);
    set_gic(gic_v3);
    set_spi_num(0x52);
    set_plat_features(PLAT_ENABLE_PAN);

    return 0;
}

/*
 * This function passes control to the Secure Payload image (BL32) for the first
 * time on the primary cpu after a cold boot. It assumes that a valid secure
 * context has already been created by itrusteed_setup() which can be directly
 * used. It also assumes that a valid non-secure context has been initialised by
 * PSCI so it does not need to save and restore any non-secure state. This
 * function performs a synchronous entry into the Secure payload. The SP passes
 * control back to this routine through a SMC.
 */
entry_point_info_t g_image_info;
static int32_t itrusteed_init(void)
{
	uint32_t linear_id = plat_my_core_pos();
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	entry_point_info_t *itrustee_entry_point = NULL;
	uint64_t rc;
	uint64_t mpidr = read_mpidr();
	/* set the primary cpu */
	set_primary_cpu_mpidr(mpidr);
	/*
	 * Get information about the Secure Payload (BL32) image. Its
	 * absence is a critical failure.
	 */
	itrustee_entry_point = &g_image_info;

	cm_init_my_context(itrustee_entry_point);


#ifdef BOOT_BL32_FROM_OTHER_EXCEPTION
	/* set el3 fiq bit for itrustee init */
	cpu_context_t *ctx = NULL;
	el3_state_t *state = NULL;
	uint32_t scr_el3;
	ctx = cm_get_context(GET_SECURITY_STATE(itrustee_entry_point->h.attr));
	state = get_el3state_ctx(ctx);
	scr_el3 = read_ctx_reg(state, CTX_SCR_EL3);
	scr_el3 &= ~SCR_FIQ_BIT;
	write_ctx_reg(state, CTX_SCR_EL3, scr_el3);

	/* save nosecure context and disable interrupt during init */
	cm_el1_sysregs_context_save(NON_SECURE);
	fpregs_context_save(get_fpregs_ctx(cm_get_context(NON_SECURE)));
#endif
	/*
	 * Arrange for an entry into the test secure payload. It will be
	 * returned via ITRUSTEE_ENTRY_DONE case
	 */
	rc = itrusteed_synchronous_sp_entry(itrustee_ctx);
	assert(rc != 0);
	return rc;
}

/*
 * Secure Payload Dispatcher setup. The SPD finds out the SP entrypoint and type
 * (aarch32/aarch64) if not already known and initialises the context for entry
 * into the SP for its initialisation.
 */
int32_t itrusteed_setup(void)
{
    printf ("itrusteed_setup start...");
    int32_t ret = set_teeos_cfg();
    if (ret != 0) {
        ERROR("set teeos mem failed\n");
        return ITRUSTEE_SETUP_FAIL;
    }

	printf ("1..");

    ret = load_teeos(ITRUSTEE_IMG_ADDR);
    if (ret != 0) {
        ERROR("load teeos failed\n");
        return ITRUSTEE_SETUP_FAIL;
    }

	printf ("2..");

	entry_point_info_t *image_info = &g_image_info;
    	image_info->pc = get_teeos_code_start();

	if (!copy_teeos_cfg()) {
        	ERROR("copy teeos cfg failed\n");
        	return ITRUSTEE_SETUP_FAIL;
    	}
	
	uint32_t linear_id;

	linear_id = plat_my_core_pos();
#if 0
	/*
	 * Get information about the Secure Payload (BL32) image. Its
	 * absence is a critical failure.
	 * conditionally include the SPD service
	 */
	image_info = bl31_plat_get_next_image_ep_info(SECURE);
	if (image_info == NULL) {
		WARN("No ITRUSTEE provided by BL2 boot loader, Booting device"
			" without ITRUSTEE initialization. SMC`s destined for ITRUSTEE"
			" will return SMC_UNK\n");
		return ITRUSTEE_SETUP_FAIL;
	}
	assert(image_info != NULL);
	/*
	 * If there's no valid entry point for SP, we return a non-zero value
	 * signalling failure initializing the service. We bail out without
	 * registering any handlers
	 */
	if (image_info->pc == INVALID_PC_ADDR)
		return ITRUSTEE_SETUP_FAIL;
#endif
	/*
	 * We could inspect the SP image and determine its execution
	 * state i.e whether AArch32 or AArch64. Assuming it's AArch64
	 * for the time being.
	 */
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	itrusteed_init_itrustee_ep_state(image_info,
					 ITRUSTEE_AARCH64,
					 image_info->pc,
					 itrustee_ctx);
	printf ("4..");

	/*
	 * All ITRUSTEED initialization done. Now register our init function
	 * with BL31 for deferred invocation
	 */
	ret = itrusteed_init();
    if (ret == 0) {
        ERROR("itrusteed init failed\n");
        return ITRUSTEE_SETUP_FAIL;
    }

    printf("itrusteed init success\n");
	return 0;
}

/*
 * This function ID is used only by the itrustee to indicate that it has
 * finished handling a S-EL1 interrupt or was preempted by a higher
 * priority pending EL3 interrupt. Execution should resume
 * in the normal world.
 * case ITRUSTEE_HANDLED_S_EL1_INTR:
 * case ITRUSTEE_HANDLED_S_EL1_FIQ_AARCH32:
 */
static uintptr_t smc_handle_s_el1(itrustee_context_t *itrustee_ctx,
				  void *handle, uint32_t ns)
{
	if (ns != SECURE_WORLD_FLAG)
		SMC_RET1((uintptr_t)handle, SMC_UNK);

	assert(handle == cm_get_context(SECURE));
	assert(itrustee_ctx != NULL);
	cpu_context_t *ns_cpu_context = NULL;
	/*
	 * Restore the relevant EL3 state which saved to service
	 * this SMC.
	 */
	if (get_yield_smc_active_flag(itrustee_ctx->state) != SMC_INACTIVE) {
		SMC_SET_EL3(&itrustee_ctx->cpu_ctx,
			    CTX_SPSR_EL3,
			    itrustee_ctx->saved_spsr_el3);
		SMC_SET_EL3(&itrustee_ctx->cpu_ctx,
			    CTX_ELR_EL3,
			    itrustee_ctx->saved_elr_el3);
	}

	/* Get a reference to the non-secure context */
	ns_cpu_context = cm_get_context(NON_SECURE);
	assert(ns_cpu_context != NULL);

	/*
	 * Restore non-secure state. There is no need to save the
	 * secure system register context since the itrustee was supposed
	 * to preserve it during S-EL1 interrupt handling.
	 */
	cm_el1_sysregs_context_restore(NON_SECURE);
	fpregs_context_restore(get_fpregs_ctx(cm_get_context(NON_SECURE)));
	cm_set_next_eret_context(NON_SECURE);
	SMC_RET0((uintptr_t)ns_cpu_context);
}

/*
 * This function ID is used only by the SP to indicate it has
 * finished initialising itself after a cold boot
 * case ITRUSTEE_ENTRY_DONE:
 * case ITRUSTEE_ENTRY_DONE_AARCH32:
 */
static void smc_handle_entry_done(itrustee_context_t *itrustee_ctx,
				  u_register_t x1, u_register_t *flags)
{
	/*
	 * Stash the SP entry points information. This is done
	 * only once on the primary cpu
	 */
	uint64_t rc;
	itrustee_vectors_t* itrustee_vectors_tmp = (itrustee_vectors_t *)(uintptr_t)x1;
	set_itrustee_vectors_t(itrustee_vectors_tmp);
    if (itrustee_vectors_tmp != NULL) {
		set_itrustee_pstate(itrustee_ctx->state, ITRUSTEE_PSTATE_ON);
		/*
		 * itrustee has been successfully initialized. Register
		 * power managemnt hooks with PSCI
		 */
		const spd_pm_ops_t *itrusteed_pm_tmp = get_itrusteed_pm();
		psci_register_spd_pm_hook(itrusteed_pm_tmp);

		/*
		 * Register an interrupt handler for S-EL1 interrupts
		 * when generated during code executing in the
		 * non-secure state.
		 */
		*flags = 0;
		set_interrupt_rm_flag(*flags, NON_SECURE);
		rc = register_interrupt_type_handler(INTR_TYPE_S_EL1,
						     itrusteed_sel1_interrupt_handler,
						     *flags);
		if (rc != 0)
			panic();
	}

	/*
	 * SP reports completion. The SPD must have initiated
	 * the original request through a synchronous entry
	 * into the SP. Jump back to the original C runtime
	 * context.
	 */
	itrusteed_synchronous_sp_exit(itrustee_ctx, x1);
}

/*
 * This function ID is used only by the SP to indicate it has finished
 * aborting a preempted Yielding SMC Call.
 * case ITRUSTEE_ABORT_DONE:
 * *********
 * These function IDs are used only by the SP to indicate it has
 * finished:
 * 1. turning itself on in response to an earlier psci
 *    cpu_on request
 * 2. resuming itself after an earlier psci cpu_suspend
 *    request.
 * case ITRUSTEE_ON_DONE:
 * case ITRUSTEE_ON_DONE_AARCH32:
 * case ITRUSTEE_RESUME_DONE:
 * case ITRUSTEE_RESUME_DONE_AARCH32:
 * ****
 * These function IDs are used only by the SP to indicate it has
 * finished:
 * 1. suspending itself after an earlier psci cpu_suspend
 *    request.
 * 2. turning itself off in response to an earlier psci
 *    cpu_off request.
 * case ITRUSTEE_OFF_DONE:
 * case ITRUSTEE_SUSPEND_DONE:
 * case ITRUSTEE_SUSPEND_DONE_AARCH32:
 * case ITRUSTEE_SYSTEM_OFF_DONE:
 * case ITRUSTEE_SYSTEM_RESET_DONE:
 */
static void smc_handle_abort_on_resume(itrustee_context_t *itrustee_ctx, u_register_t x1)
{
	/*
	 * SP reports completion. The SPD must have initiated the
	 * original request through a synchronous entry into the SP.
	 * Jump back to the original C runtime context, and pass x1 as
	 * return value to the caller
	 */
	itrusteed_synchronous_sp_exit(itrustee_ctx, x1);
}

static uintptr_t smc_handle_std_request(itrustee_context_t *itrustee_ctx,
					smc_registers_t registers_t,
					const void *handle, uint32_t smc_fid,
					uint32_t ns)
{
	if (ns == SECURE_WORLD_FLAG)
		SMC_RET1((uintptr_t)handle, SMC_UNK);
	assert(handle == cm_get_context(NON_SECURE));
	cm_el1_sysregs_context_save(NON_SECURE);
	fpregs_context_save(get_fpregs_ctx(cm_get_context(NON_SECURE)));
	assert(&itrustee_ctx->cpu_ctx == cm_get_context(SECURE));
	/*
	 * Restore the correct state considering if the
	 * OS has been active.
	 */
	itrustee_vectors_t* itrustee_vectors_tmp = get_itrustee_vectors_t();
	assert(itrustee_vectors_tmp != NULL);
	if (get_yield_smc_active_flag(itrustee_ctx->state) != SMC_INACTIVE) {
		cm_set_elr_spsr_el3(SECURE,
				    (uintptr_t)&itrustee_vectors_tmp->irq_return_entry,
				    SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS));
	} else {
		cm_set_elr_spsr_el3(SECURE, (uintptr_t)&itrustee_vectors_tmp->yield_smc_entry,
				    SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS));
	}

	cm_el1_sysregs_context_restore(SECURE);
	fpregs_context_restore(get_fpregs_ctx(cm_get_context(SECURE)));
	cm_set_next_eret_context(SECURE);

	if (get_yield_smc_active_flag(itrustee_ctx->state) != SMC_INACTIVE) {
		SMC_RET0((uintptr_t)&itrustee_ctx->cpu_ctx);
	} else {
		set_yield_smc_active_flag(itrustee_ctx->state);
		SMC_RET5((uintptr_t)&itrustee_ctx->cpu_ctx, smc_fid, registers_t.x1,
			 registers_t.x2, registers_t.x3, registers_t.x4);
	}
}

static uintptr_t smc_handle_std_ree_siq(uint32_t smc_fid,
					itrustee_context_t *itrustee_ctx,
					u_register_t x1, void *handle,
					uint32_t ns)
{
	if (ns == SECURE_WORLD_FLAG)
		SMC_RET1((uintptr_t)handle, SMC_UNK);

	assert(handle == cm_get_context(NON_SECURE));

	cm_el1_sysregs_context_save(NON_SECURE);
	fpregs_context_save(get_fpregs_ctx(cm_get_context(NON_SECURE)));

	assert(&itrustee_ctx->cpu_ctx == cm_get_context(SECURE));

	itrustee_ctx->saved_spsr_el3 = SMC_GET_EL3(&itrustee_ctx->cpu_ctx,
						   CTX_SPSR_EL3);
	itrustee_ctx->saved_elr_el3 = SMC_GET_EL3(&itrustee_ctx->cpu_ctx,
						  CTX_ELR_EL3);
	itrustee_vectors_t* itrustee_vectors_tmp = get_itrustee_vectors_t();
	assert(itrustee_vectors_tmp != NULL);
	cm_set_elr_spsr_el3(SECURE,
			    (uintptr_t)&itrustee_vectors_tmp->fast_smc_entry,
			    SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS));

	write_ctx_reg(get_gpregs_ctx(&itrustee_ctx->cpu_ctx), CTX_GPREG_X1, x1);
	(void)itrusteed_synchronous_sp_entry(itrustee_ctx);
	/* Restore non-secure state */
	cm_el1_sysregs_context_restore(NON_SECURE);
	fpregs_context_restore(get_fpregs_ctx(cm_get_context(NON_SECURE)));
	cm_set_next_eret_context(NON_SECURE);
	SMC_RET1((uintptr_t)handle, smc_fid);
}

static uintptr_t smc_handle_std_response(uint32_t smc_fid,
					 itrustee_context_t *itrustee_ctx,
					 smc_registers_t registers_t,
					 const void *handle, uint32_t ns)
{
	if (ns != SECURE_WORLD_FLAG)
		SMC_RET1((uintptr_t)handle, SMC_UNK);
	/* Forward secure responses to NS */
	cpu_context_t *ns_cpu_context = NULL;

	assert(handle == cm_get_context(SECURE));
	cm_el1_sysregs_context_save(SECURE);
	fpregs_context_save(get_fpregs_ctx(cm_get_context(SECURE)));

	/* Get a reference to the non-secure context */
	ns_cpu_context = cm_get_context(NON_SECURE);
	assert(ns_cpu_context != NULL);

	/* Restore non-secure state */
	cm_el1_sysregs_context_restore(NON_SECURE);
	fpregs_context_restore(get_fpregs_ctx(cm_get_context(NON_SECURE)));
	cm_set_next_eret_context(NON_SECURE);
	clr_yield_smc_active_flag(itrustee_ctx->state);
	SMC_RET4((uintptr_t)ns_cpu_context, smc_fid, registers_t.x1,
		 registers_t.x2, registers_t.x3);
}

static uintptr_t smc_handle_std_crash(itrustee_context_t *itrustee_ctx,
				      smc_registers_t registers_t, const void *handle,
				      uint32_t ns)
{
	if (ns != SECURE_WORLD_FLAG)
		SMC_RET1((uintptr_t)handle, SMC_UNK);
	NOTICE("notify teeos has crashed\n");
	/* Secure OS has crashed, set the flag and return to ns */
	cpu_context_t *ns_cpu_context = NULL;
	assert(handle == cm_get_context(SECURE));

	set_std_crash_flag(itrustee_ctx->state);

	/* Get a reference to the non-secure context */
	ns_cpu_context = cm_get_context(NON_SECURE);
	assert(ns_cpu_context != NULL);

	/* Restore non-secure state */
	cm_el1_sysregs_context_restore(NON_SECURE);
	fpregs_context_restore(get_fpregs_ctx(cm_get_context(NON_SECURE)));
	cm_set_next_eret_context(NON_SECURE);
	SMC_RET4((uintptr_t)ns_cpu_context, ITRUSTEE_STD_CRASH, registers_t.x1,
		 registers_t.x2, registers_t.x3);
}

static void dump_data(const uint8_t* data, uint32_t len)
{
    uint32_t i;
    ERROR("buffer len %d\n", len);
    if ((NULL == data) || (0 == len))
        return;
    uint32_t loop = len / 8;
    for (i = 0; i < loop*8; i=i+8) {
        ERROR("%x %x %x %x %x %x %x %x", *(data + i), *(data + i + 1), *(data + i + 2),
            *(data + i + 3),*(data + i + 4), *(data + i + 5),*(data + i + 6), *(data + i + 7));
    }
    for(i = loop*8; i < len; i++){
        ERROR("%x", *(data + i));
    }
    ERROR("\n");
    return;
}

/*
 * This function is responsible for handling all SMCs in the Trusted OS/App
 * range from the non-secure state as defined in the SMC Calling Convention
 * Document. It is also responsible for communicating with the Secure payload
 * to delegate work and return results back to the non-secure state. Lastly it
 * will also return any information that the secure payload needs to do the
 * work assigned to it.
 */

static uintptr_t itrusteed_smc_handler(uint32_t smc_fid, u_register_t x1,
				       u_register_t x2, u_register_t x3,
				       u_register_t x4, void *cookie,
				       void *handle, u_register_t flags)
{
    ERROR("=====itrusteed smc handler 0x%x=====\n", smc_fid);
	uint32_t linear_id = plat_my_core_pos();
	/* Determine which security state this SMC originated from */
	uint32_t ns = is_caller_non_secure(flags);
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	smc_registers_t registers_t = { x1, x2, x3, x4 };
	/*
	 * For calls comming from non-secure side after the OS signals
	 * it has crashed just return to NS side, no more forwarding
	 */
	assert(itrustee_ctx != NULL);
	if (ns != SECURE_WORLD_FLAG &&
	    get_std_crash_flag(itrustee_ctx->state) != STD_NO_CRASH_FLAG)
		SMC_RET1((uintptr_t)handle, ITRUSTEE_STD_CRASH);

	switch (smc_fid) {
	/*
	 * This function ID is used only by the itrustee to indicate that it has
	 * finished handling a S-EL1 interrupt or was preempted by a higher
	 * priority pending EL3 interrupt. Execution should resume
	 * in the normal world.
	 */
	case ITRUSTEE_HANDLED_S_EL1_INTR:
	case ITRUSTEE_HANDLED_S_EL1_FIQ_AARCH32:
		return smc_handle_s_el1(itrustee_ctx, handle, ns);
	/*
	 * This function ID is used only by the SP to indicate it has
	 * finished initialising itself after a cold boot
	 */
	case ITRUSTEE_ENTRY_DONE:
    case ITRUSTEE_ENTRY_DONE_AARCH32:
		if (ns == SECURE_WORLD_FLAG)
			smc_handle_entry_done(itrustee_ctx, x1, &flags);
		break;
	/*
	 * This function ID is used only by the SP to indicate it has finished
	 * aborting a preempted Yielding SMC Call.
	 */
	case ITRUSTEE_ABORT_DONE:

	/*
	 * These function IDs are used only by the SP to indicate it has
	 * finished:
	 * 1. turning itself on in response to an earlier psci
	 *    cpu_on request
	 * 2. resuming itself after an earlier psci cpu_suspend
	 *    request.
	 */
	case ITRUSTEE_ON_DONE:
	case ITRUSTEE_ON_DONE_AARCH32:
	case ITRUSTEE_RESUME_DONE:
	case ITRUSTEE_RESUME_DONE_AARCH32:
	/*
	 * These function IDs are used only by the SP to indicate it has
	 * finished:
	 * 1. suspending itself after an earlier psci cpu_suspend
	 *    request.
	 * 2. turning itself off in response to an earlier psci
	 *    cpu_off request.
	 */
	case ITRUSTEE_SUSPEND_DONE:
	case ITRUSTEE_SUSPEND_DONE_AARCH32:
		if (ns != SECURE_WORLD_FLAG)
			SMC_RET1((uintptr_t)handle, SMC_UNK);

		smc_handle_abort_on_resume(itrustee_ctx, x1);
		break;
	case ITRUSTEE_STD_REQUEST:
		return smc_handle_std_request(itrustee_ctx, registers_t, handle, smc_fid, ns);
	case ITRUSTEE_STD_REE_SIQ:
		return smc_handle_std_ree_siq(smc_fid, itrustee_ctx, x1, handle, ns);
	case ITRUSTEE_STD_RESPONSE:
        dump_data((void *)(0xbfc3000), 64);
		return smc_handle_std_response(smc_fid, itrustee_ctx, registers_t, handle, ns);
	case ITRUSTEE_STD_CRASH:
		return smc_handle_std_crash(itrustee_ctx, registers_t, handle, ns);
	default:
		break;
	}

	SMC_RET1((uintptr_t)handle, SMC_UNK);
}

/* Define a SPD runtime service descriptor for fast SMC calls */
DECLARE_RT_SVC(
	itrusteed_fast,
	OEN_TOS_START,
	OEN_TOS_END,
	SMC_TYPE_FAST,
	NULL,
	itrusteed_smc_handler
);

/* Define a SPD runtime service descriptor for Yielding SMC Calls */
DECLARE_RT_SVC(
	itrusteed_std,
	OEN_TOS_START,
	OEN_TOS_END,
	SMC_TYPE_YIELD,
	NULL,
	itrusteed_smc_handler
);
