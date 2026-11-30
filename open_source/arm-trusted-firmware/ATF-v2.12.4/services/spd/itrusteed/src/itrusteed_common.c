/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: Secure Payload common APIs
 * Author: MPU Team
 */
#include "itrusteed_common.h"

#include <string.h>
#include <assert.h>
#include <arch_helpers.h>
#include <context_mgmt.h>
#include "itrusteed_private.h"
#include "itrusteed_helpers.h"

/*
 * Given a secure payload entrypoint info pointer, entry point PC, register
 * width, cpu id & pointer to a context data structure, this function will
 * initialize itrustee context and entry point info for the secure payload
 */
void itrusteed_init_itrustee_ep_state(struct entry_point_info *ep,
				      uint32_t rw,
				      uintptr_t pc,
				      itrustee_context_t *itrustee_ctx)
{
	uint32_t ep_attr;
	uint32_t ee;
	uint32_t daif;
	/* Passing a NULL context is a critical programming error */
	assert(itrustee_ctx != NULL);
	assert(ep != NULL);
	assert(pc != INVALID_PC_ADDR);

	/*
	 * We support AArch64 ITRUSTEE for now.
	 * Associate this context with the cpu specified
	 */
	ee = (uint32_t)SPSR_E_LITTLE;
	itrustee_ctx->mpidr = read_mpidr_el1();
	itrustee_ctx->state = (uint32_t)ITRUSTEE_PSTATE_OFF;
	set_itrustee_pstate(itrustee_ctx->state, ITRUSTEE_PSTATE_OFF);
	clr_yield_smc_active_flag(itrustee_ctx->state);

	cm_set_context(&itrustee_ctx->cpu_ctx, SECURE);

	/* initialise an entrypoint to set up the CPU context */
	ep_attr = SECURE | EP_ST_ENABLE;
#if 0
	bool ee_bit_flag = (read_sctlr_el3() & SCTLR_EE_BIT) == 0 ? false : true;
	if (ee_bit_flag) {
		ep_attr |= EP_EE_BIG;
		ee = SPSR_E_BIG;
	}
#else
    ep_attr |= EP_EE_BIG;
    ee = SPSR_E_BIG;
#endif
	SET_PARAM_HEAD(ep, PARAM_EP, VERSION_1, ep_attr);
	ep->pc = pc;
	if (rw == ITRUSTEE_AARCH64) {
		ep->spsr = SPSR_64(MODE_EL1, MODE_SP_ELX, DISABLE_ALL_EXCEPTIONS);
	} else {
		daif = DAIF_ABT_BIT | DAIF_IRQ_BIT | DAIF_FIQ_BIT;
		ep->spsr = SPSR_MODE32(MODE32_svc, pc & SPSR_T_MASK, ee, daif);
	}

	(void)memset(&ep->args, 0, sizeof(ep->args));
}

/*
 * This function takes an SP context pointer and:
 * 1. Applies the S-EL1 system register context from itrustee_ctx->cpu_ctx.
 * 2. Saves the current C runtime state (callee saved registers) on the stack
 *    frame and saves a reference to this state.
 * 3. Calls el3_exit() so that the EL3 system and general purpose registers
 *    from the itrustee_ctx->cpu_ctx are used to enter the secure payload image.
 */
uint64_t itrusteed_synchronous_sp_entry(itrustee_context_t *itrustee_ctx)
{
	uint64_t rc;
	assert(itrustee_ctx != NULL);
	assert(itrustee_ctx->c_rt_ctx == INVALID_C_RT_CTX);

	/* Apply the Secure EL1 system register context and switch to it */
	assert(cm_get_context(SECURE) == &itrustee_ctx->cpu_ctx);

	cm_el1_sysregs_context_restore(SECURE);
	cm_set_next_eret_context(SECURE);
	rc = itrusteed_enter_sp(&itrustee_ctx->c_rt_ctx);
#if ENABLE_ASSERTIONS
	itrustee_ctx->c_rt_ctx = INVALID_C_RT_CTX;
#endif

	return rc;
}

/*
 * This function takes an SP context pointer and:
 * 1. Saves the S-EL1 system register context tp itrustee_ctx->cpu_ctx.
 * 2. Restores the current C runtime state (callee saved registers) from the
 *    stack frame using the reference to this state saved in itrusteed_enter_sp().
 * 3. It does not need to save any general purpose or EL3 system register state
 *    as the generic smc entry routine should have saved those.
 */
void itrusteed_synchronous_sp_exit(itrustee_context_t *itrustee_ctx, uint64_t ret)
{
	assert(itrustee_ctx != NULL);
	/* Save the Secure EL1 system register context */
	assert(cm_get_context(SECURE) == &itrustee_ctx->cpu_ctx);
	cm_el1_sysregs_context_save(SECURE);
	int64_t init_context_saved = get_itrustee_init_context_saved();

	itrustee_context_t* itrustee_context_tmp = get_itrusteed_sp_init_context();
	assert(itrustee_context_tmp != NULL);
	if (init_context_saved == INIT_CONTEXT_NOT_SAVED) {
        (void)memcpy(itrustee_context_tmp, itrustee_ctx, sizeof(*itrustee_context_tmp));
		set_itrustee_init_context_saved(INIT_CONTEXT_SAVED);
	}
	assert(itrustee_ctx->c_rt_ctx != INVALID_C_RT_CTX);
	itrusteed_exit_sp(itrustee_ctx->c_rt_ctx, ret);
	printf("sp exit: Should never reach here\n");
	assert(0);
}
