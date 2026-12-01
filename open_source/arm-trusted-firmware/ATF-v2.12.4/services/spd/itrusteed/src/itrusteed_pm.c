/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: itrusteed pm handler
 * Author: MPU Team
 */
#include <assert.h>
#include <bl_common.h>
#include <context_mgmt.h>
#include <arch_helpers.h>
#include <platform.h>
#include <runtime_svc.h>
#include <string.h>
#include <context.h>
#include <spinlock.h>
#include "itrusteed_common.h"
#include "itrusteed_private.h"

static uint32_t g_cpu_initialized[ITRUSTEED_CORE_COUNT];

/* need to be implemented */
static int32_t is_system_suspend(void)
{
    return 1;
}

/*
 * The target cpu is being turned on. Allow the ITRUSTEED/ITRUSTEE to perform any actions
 * needed. Nothing at the moment.
 */
static void itrusteed_cpu_on_handler(u_register_t target_cpu)
{
    (void)target_cpu;
}

/*
 * This cpu is being turned off. Allow the ITRUSTEED/ITRUSTEE to perform
 * any actions needed
 */
static int32_t itrusteed_cpu_off_handler(u_register_t unused)
{
	uint32_t linear_id = plat_my_core_pos();
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	assert(itrustee_ctx != NULL);
	assert(get_itrustee_pstate(itrustee_ctx->state) == ITRUSTEE_PSTATE_ON);
	/*
	 * Abort any preempted SMC request before overwriting the SECURE
	 * context.
	 */
	set_itrustee_pstate(itrustee_ctx->state, ITRUSTEE_PSTATE_OFF);

	return 0;
}

/*
 * This cpu is being suspended. S-EL1 state must have been saved in the
 * resident cpu (mpidr format) if it is a UP/UP migratable ITRUSTEE.
 */
static void itrusteed_cpu_suspend_handler(u_register_t max_off_pwrlvl)
{
	int32_t rc;
	uint64_t power_state = 0;
	uint32_t linear_id = plat_my_core_pos();
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	assert(itrustee_ctx != NULL);

	itrustee_vectors_t* itrustee_vectors_tmp = get_itrustee_vectors_t();
	(void)max_off_pwrlvl;
	assert(itrustee_vectors_tmp != NULL);
	assert(get_itrustee_pstate(itrustee_ctx->state) == ITRUSTEE_PSTATE_ON);
	/*
	 * Abort any preempted SMC request before overwriting the SECURE
	 * context.
	 */
	if (is_system_suspend() != 0)
		power_state = CPU_IDLE_STATE; /* stand for cpu idle */
	else
		power_state = CPU_SUSPEND_STATE; /* stand for cpu suspend */

	/* Program the entry point and enter the ITRUSTEE */
	write_ctx_reg(get_gpregs_ctx(&itrustee_ctx->cpu_ctx),
		      CTX_GPREG_X0,
		      power_state);
	itrustee_ctx->saved_spsr_el3 = SMC_GET_EL3(&itrustee_ctx->cpu_ctx,
						   CTX_SPSR_EL3);
	itrustee_ctx->saved_elr_el3 = SMC_GET_EL3(&itrustee_ctx->cpu_ctx,
						  CTX_ELR_EL3);
	cm_set_elr_spsr_el3(SECURE, (uintptr_t)&itrustee_vectors_tmp->cpu_suspend_entry,
			    SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS));
	rc = itrusteed_synchronous_sp_entry(itrustee_ctx);
	/*
	 * Read the response from the ITRUSTEE. A non-zero return means that
	 * something went wrong while communicating with the ITRUSTEE.
	 */
	if (rc != 0)
		panic();
	/* Update its context to reflect the state the ITRUSTEE is in */
	set_itrustee_pstate(itrustee_ctx->state, ITRUSTEE_PSTATE_SUSPEND);
}

/*
 * This cpu has been turned on. Enter the ITRUSTEE to initialise S-EL1 and other bits
 * before passing control back to the Secure Monitor. Entry in S-EL1 is done
 * after initialising minimal architectural state that guarantees safe
 * execution.
 */
static void itrusteed_cpu_on_finish_handler(u_register_t unused)
{
	int32_t rc;
	uint32_t linear_id = plat_my_core_pos();
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	assert(itrustee_ctx != NULL);
	entry_point_info_t itrustee_on_entrypoint;
	el3_state_t *state = NULL;

	itrustee_vectors_t* itrustee_vectors_tmp = get_itrustee_vectors_t();
	assert(itrustee_vectors_tmp != NULL);
	assert(get_itrustee_pstate(itrustee_ctx->state) == ITRUSTEE_PSTATE_OFF);
	set_itrustee_pstate(itrustee_ctx->state, ITRUSTEE_PSTATE_ON);

	uint64_t mpidr = read_mpidr();
	uint64_t primary_cpu_mpidr_tmp = get_primary_cpu_mpidr();
	if (linear_id >= ITRUSTEED_CORE_COUNT)
		return;

	bool condition = (g_cpu_initialized[linear_id] == CPU_INIT_DONE ||
		mpidr == primary_cpu_mpidr_tmp);
	if (!condition) {
		itrustee_context_t* itrusteed_sp_init_context = get_itrusteed_sp_init_context();
		assert(itrusteed_sp_init_context != NULL);
	    (void)memcpy(&itrustee_ctx->cpu_ctx, &(itrusteed_sp_init_context->cpu_ctx), sizeof(cpu_context_t));
		(void)memset(&itrustee_on_entrypoint, 0, sizeof(itrustee_on_entrypoint));
		/* Initialise this cpu's secure context */
		itrusteed_init_itrustee_ep_state(&itrustee_on_entrypoint,
						 ITRUSTEE_AARCH64,
						 (uintptr_t)&itrustee_vectors_tmp->cpu_on_entry,
						 itrustee_ctx);
		state = get_el3state_ctx(&itrustee_ctx->cpu_ctx);
		write_ctx_reg(state, CTX_ELR_EL3, itrustee_on_entrypoint.pc);
		write_ctx_reg(state, CTX_SPSR_EL3, itrustee_on_entrypoint.spsr);
    }
	/* Enter the ITRUSTEE */
	rc = itrusteed_synchronous_sp_entry(itrustee_ctx);
	g_cpu_initialized[linear_id] = CPU_INIT_DONE;
	/*
	 * Read the response from the ITRUSTEE. A non-zero return means that
	 * something went wrong while communicating with the SP.
	 */
	if (rc != 0)
		panic();
	/* Update its context to reflect the state the SP is in */
	set_itrustee_pstate(itrustee_ctx->state, ITRUSTEE_PSTATE_ON);
}

/*
 * This cpu has resumed from suspend. The SPD saved the ITRUSTEE context when it
 * completed the preceding suspend call. Use that context to program an entry
 * into the ITRUSTEE to allow it to do any remaining book keeping
 */
static void itrusteed_cpu_suspend_finish_handler(u_register_t max_off_pwrlvl)
{
	int32_t rc;
	uint64_t power_state = 0;
	uint32_t linear_id = plat_my_core_pos();
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	assert(itrustee_ctx != NULL);

	(void)max_off_pwrlvl;
	itrustee_vectors_t* itrustee_vectors_tmp = get_itrustee_vectors_t();
	assert(itrustee_vectors_tmp != NULL);
	assert(get_itrustee_pstate(itrustee_ctx->state) == ITRUSTEE_PSTATE_SUSPEND);

	if (is_system_suspend() != 0)
		power_state = CPU_IDLE_STATE; /* stand for cpu idle */
	else
		power_state = CPU_SUSPEND_STATE; /* stand for cpu suspend */

	/* Program the entry point, max_off_pwrlvl and enter the SP */
	write_ctx_reg(get_gpregs_ctx(&itrustee_ctx->cpu_ctx),
		      CTX_GPREG_X0,
		      power_state);
	itrustee_ctx->saved_spsr_el3 = SMC_GET_EL3(&itrustee_ctx->cpu_ctx,
						   CTX_SPSR_EL3);
	itrustee_ctx->saved_elr_el3 = SMC_GET_EL3(&itrustee_ctx->cpu_ctx,
						  CTX_ELR_EL3);
	cm_set_elr_spsr_el3(SECURE, (uintptr_t)&itrustee_vectors_tmp->cpu_resume_entry,
			    SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS));
	rc = itrusteed_synchronous_sp_entry(itrustee_ctx);
	/*
	 * Read the response from the ITRUSTEE. A non-zero return means that
	 * something went wrong while communicating with the ITRUSTEE.
	 */
	if (rc != 0)
		panic();
	/* Update its context to reflect the state the SP is in */
	set_itrustee_pstate(itrustee_ctx->state, ITRUSTEE_PSTATE_ON);
}

/*
 * Return the type of ITRUSTEE the ITRUSTEED is dealing with. Report the current resident
 * cpu (mpidr format) if it is a UP/UP migratable ITRUSTEE.
 */
static int32_t itrusteed_cpu_migrate_info(u_register_t *resident_cpu)
{
	(void)resident_cpu;
	return ITRUSTEE_MIGRATE_INFO;
}

/*
 * System is about to be switched off. Allow the ITRUSTEED/ITRUSTEE to perform
 * any actions needed.
 */
static void itrusteed_system_off(void)
{
	uint32_t linear_id = plat_my_core_pos();
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	itrustee_vectors_t* itrustee_vectors_tmp = get_itrustee_vectors_t();

	assert(itrustee_vectors_tmp != NULL);
	assert(itrustee_ctx != NULL);
	assert(get_itrustee_pstate(itrustee_ctx->state) == ITRUSTEE_PSTATE_ON);

	/* Program the entry point */
	cm_set_elr_spsr_el3(SECURE, (uintptr_t)&itrustee_vectors_tmp->system_off_entry,
			    SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS));
	/*
	 * Enter the ITRUSTEE. We do not care about the return value because we
	 * must continue the shutdown anyway
	 */
	NOTICE("itrusteed system off\n");
	(void)itrusteed_synchronous_sp_entry(itrustee_ctx);
}

/*
 * System is about to be reset. Allow the ITRUSTEED/ITRUSTEE to perform
 * any actions needed.
 */
static void itrusteed_system_reset(void)
{
	uint32_t linear_id = plat_my_core_pos();
	itrustee_context_t *itrustee_ctx = get_itrusteed_sp_context(linear_id);
	itrustee_vectors_t *itrustee_vectors_tmp = get_itrustee_vectors_t();

	assert(itrustee_vectors_tmp != NULL);
	assert(itrustee_ctx != NULL);
	assert(get_itrustee_pstate(itrustee_ctx->state) == ITRUSTEE_PSTATE_ON);
	/*
	 * Abort any preempted SMC request before overwriting the SECURE
	 * context.
	 * Program the entry point
	 */
	cm_set_elr_spsr_el3(SECURE, (uintptr_t)&itrustee_vectors_tmp->system_reset_entry,
			    SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS));
	/*
	 * Enter the ITRUSTEE. We do not care about the return value because we
	 * must continue the reset anyway
	 */
	NOTICE("itrusteed system reset\n");
	(void)itrusteed_synchronous_sp_entry(itrustee_ctx);
}

/*
 * Structure populated by the ITRUSTEE Dispatcher to be given a chance to perform any
 * ITRUSTEE bookkeeping before PSCI executes a power management operation.
 */
static const spd_pm_ops_t g_itrusteed_pm = {
	.svc_on = itrusteed_cpu_on_handler,
	.svc_off = itrusteed_cpu_off_handler,
	.svc_suspend = itrusteed_cpu_suspend_handler,
	.svc_on_finish = itrusteed_cpu_on_finish_handler,
	.svc_suspend_finish = itrusteed_cpu_suspend_finish_handler,
	.svc_migrate = NULL,
	.svc_migrate_info = itrusteed_cpu_migrate_info,
	.svc_system_off = itrusteed_system_off,
	.svc_system_reset = itrusteed_system_reset
};

const spd_pm_ops_t *get_itrusteed_pm()
{
	return &g_itrusteed_pm;
}
