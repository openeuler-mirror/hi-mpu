/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: itrusteed private defines
 * Author: MPU Team
 */
#ifndef ITRUSTEED_PRIVATE_H
#define ITRUSTEED_PRIVATE_H

#include <arch.h>
#include <context.h>
#include <interrupt_mgmt.h>
#include <platform_def.h>
#include <psci.h>

/*
 * Secure Payload PM state information e.g. SP is suspended, uninitialised etc
 * and macros to access the state information in the per-cpu 'state' flags
 */
#define ITRUSTEE_PSTATE_OFF        0
#define ITRUSTEE_PSTATE_ON         1
#define ITRUSTEE_PSTATE_SUSPEND    2
#define ITRUSTEE_PSTATE_SHIFT      0u
#define ITRUSTEE_PSTATE_MASK       0x3u
#define get_itrustee_pstate(state) (((state) >> ITRUSTEE_PSTATE_SHIFT) & ITRUSTEE_PSTATE_MASK)

#define clr_itrustee_pstate(state)                        \
	do {                                              \
		((state) &= ~(ITRUSTEE_PSTATE_MASK <<     \
		ITRUSTEE_PSTATE_SHIFT));                  \
	} while (0)

#define set_itrustee_pstate(st, pst)                      \
	do {                                              \
		clr_itrustee_pstate(st);                  \
		(st) |= ((pst) & ITRUSTEE_PSTATE_MASK) << \
		ITRUSTEE_PSTATE_SHIFT;                    \
	} while (0)

/* smc id added for TEE */
#define ITRUSTEE_STD_REE_SIQ                     0xb200000a
#define ITRUSTEE_STD_CRASH                       0xb200000b
#define ITRUSTEE_ENTRY_DONE_AARCH32              0xb2000000
#define ITRUSTEE_ON_DONE_AARCH32                 0xb2000001
#define ITRUSTEE_OFF_DONE_AARCH32                0xb2000002
#define ITRUSTEE_SUSPEND_DONE_AARCH32            0xb2000003
#define ITRUSTEE_RESUME_DONE_AARCH32             0xb2000004
#define ITRUSTEE_PREEMPTED_AARCH32               0xb2000005
#define ITRUSTEE_HANDLED_S_EL1_FIQ_AARCH32       0xb2000006

/*
 * Function identifiers to send smc request to SP from NS and the the repsonse
 * to NS from SP
 */
#define ITRUSTEE_STD_REQUEST                     0xb2000008
#define ITRUSTEE_STD_RESPONSE                    0xb2000009

#define CPU_INIT_DONE                            1
#define CPU_IDLE_STATE                           0
#define CPU_SUSPEND_STATE                        1
/*
 * This flag is used by the ITRUSTEED to determine if the ITRUSTEE is servicing a yielding
 * SMC request prior to programming the next entry into the ITRUSTEE e.g. if ITRUSTEE
 * execution is preempted by a non-secure interrupt and handed control to the
 * normal world. If another request which is distinct from what the ITRUSTEE was
 * previously doing arrives, then this flag will be help the ITRUSTEED to either
 * reject the new request or service it while ensuring that the previous context
 * is not corrupted.
 */
#define YIELD_SMC_ACTIVE_FLAG_SHIFT             2u
#define YIELD_SMC_ACTIVE_FLAG_MASK              1u
#define SMC_INACTIVE                            0
#define SMC_ACTIVE                              1
#define get_yield_smc_active_flag(state)                                  \
		(((state) >> YIELD_SMC_ACTIVE_FLAG_SHIFT)                 \
		 & YIELD_SMC_ACTIVE_FLAG_MASK)

#define set_yield_smc_active_flag(state)                                  \
	do {                                                              \
		((state) |=                                               \
		1u << YIELD_SMC_ACTIVE_FLAG_SHIFT);                       \
	} while (0)

#define clr_yield_smc_active_flag(state)                                  \
	do {                                                              \
		((state) &=                                               \
		~(YIELD_SMC_ACTIVE_FLAG_MASK                              \
		<< YIELD_SMC_ACTIVE_FLAG_SHIFT));                         \
	} while (0)
/*
 * This flag is used by the ITRUSTEED to determine if the ITRUSTEE has crashed in any way
 * and it is impossible to continue. The flag will disable forwarding any calls
 * to secure os system.
 */
#define INIT_CONTEXT_NOT_SAVED                0x0
#define INIT_CONTEXT_SAVED                    0x1
#define INVALID_PC_ADDR                       0x0
#define INVALID_C_RT_CTX                      0x0
#define STD_NO_CRASH_FLAG                     0x0
#define SECURE_WORLD_FLAG                     0x0
#define ITRUSTEE_SETUP_FAIL                   0x1
#define STD_SMC_CRASH_FLAG_SHIFT              0x3u
#define STD_SMC_CRASH_FLAG_MASK               0x1u
#define get_std_crash_flag(state)                                              \
		(((state) >> STD_SMC_CRASH_FLAG_SHIFT) &                       \
		STD_SMC_CRASH_FLAG_MASK)

#define set_std_crash_flag(state)                                              \
	do {                                                                   \
		((state) |=                                                    \
		1 << STD_SMC_CRASH_FLAG_SHIFT);                                \
	} while (0)

/* Secure Payload execution state information i.e. aarch32 or aarch64 */
#define ITRUSTEE_AARCH32		MODE_RW_32
#define ITRUSTEE_AARCH64		MODE_RW_64

/* The SPD should know the type of Secure Payload */
#define ITRUSTEE_TYPE_UP		PSCI_TOS_NOT_UP_MIG_CAP
#define ITRUSTEE_TYPE_UPM		PSCI_TOS_UP_MIG_CAP
#define ITRUSTEE_TYPE_MP		PSCI_TOS_NOT_PRESENT_MP

/*
 * Secure Payload migrate type information as known to the SPD. We assume that
 * the SPD is dealing with an MP Secure Payload.
 */
#define ITRUSTEE_MIGRATE_INFO		ITRUSTEE_TYPE_MP

/*
 * Number of cpus that the present on this platform. Rely on a topology
 * tree to determine this in the future to avoid assumptions about mpidr
 * allocation
 */
#define ITRUSTEED_CORE_COUNT		PLATFORM_CORE_COUNT

/*
 * Constants that allow assembler code to preserve callee-saved registers of the
 * C runtime context while performing a security state switch.
 */
#define ITRUSTEED_C_RT_CTX_X19          0x0
#define ITRUSTEED_C_RT_CTX_X20          0x8
#define ITRUSTEED_C_RT_CTX_X21          0x10
#define ITRUSTEED_C_RT_CTX_X22          0x18
#define ITRUSTEED_C_RT_CTX_X23          0x20
#define ITRUSTEED_C_RT_CTX_X24          0x28
#define ITRUSTEED_C_RT_CTX_X25          0x30
#define ITRUSTEED_C_RT_CTX_X26          0x38
#define ITRUSTEED_C_RT_CTX_X27          0x40
#define ITRUSTEED_C_RT_CTX_X28          0x48
#define ITRUSTEED_C_RT_CTX_X29          0x50
#define ITRUSTEED_C_RT_CTX_X30          0x58
#define ITRUSTEED_C_RT_CTX_SIZE         0x60
#define ITRUSTEED_C_RT_CTX_ENTRIES      (ITRUSTEED_C_RT_CTX_SIZE >> DWORD_SHIFT)

/*
 * Constants that allow assembler code to preserve caller-saved registers of the
 * SP context while performing a ITRUSTEE preemption.
 * Note: These offsets have to match with the offsets for the corresponding
 * registers in cpu_context as we are using memcpy to copy the values from
 * cpu_context to sp_ctx.
 */
#define ITRUSTEED_SP_CTX_X0             0x0
#define ITRUSTEED_SP_CTX_X1             0x8
#define ITRUSTEED_SP_CTX_X2             0x10
#define ITRUSTEED_SP_CTX_X3             0x18
#define ITRUSTEED_SP_CTX_X4             0x20
#define ITRUSTEED_SP_CTX_X5             0x28
#define ITRUSTEED_SP_CTX_X6             0x30
#define ITRUSTEED_SP_CTX_X7             0x38
#define ITRUSTEED_SP_CTX_X8             0x40
#define ITRUSTEED_SP_CTX_X9             0x48
#define ITRUSTEED_SP_CTX_X10            0x50
#define ITRUSTEED_SP_CTX_X11            0x58
#define ITRUSTEED_SP_CTX_X12            0x60
#define ITRUSTEED_SP_CTX_X13            0x68
#define ITRUSTEED_SP_CTX_X14            0x70
#define ITRUSTEED_SP_CTX_X15            0x78
#define ITRUSTEED_SP_CTX_X16            0x80
#define ITRUSTEED_SP_CTX_X17            0x88
#define ITRUSTEED_SP_CTX_SIZE           0x90
#define ITRUSTEED_SP_CTX_ENTRIES        (ITRUSTEED_SP_CTX_SIZE >> DWORD_SHIFT)

#ifndef __ASSEMBLY__

#include <stdint.h>

/*
 * The number of arguments to save during a SMC call for ITRUSTEE.
 * Currently only x1 and x2 are used by ITRUSTEE.
 */
#define ITRUSTEE_NUM_ARGS              0x2

/* AArch64 callee saved general purpose register context structure. */
DEFINE_REG_STRUCT(c_rt_regs, ITRUSTEED_C_RT_CTX_ENTRIES);

/*
 * Compile time assertion to ensure that both the compiler and linker
 * have the same double word aligned view of the size of the C runtime
 * register context.
 */
CASSERT(ITRUSTEED_C_RT_CTX_SIZE == sizeof(c_rt_regs_t), \
	assert_spd_c_rt_regs_size_mismatch);

/* SEL1 Secure payload (SP) caller saved register context structure. */
DEFINE_REG_STRUCT(sp_ctx_regs, ITRUSTEED_SP_CTX_ENTRIES);

/*
 * Compile time assertion to ensure that both the compiler and linker
 * have the same double word aligned view of the size of the C runtime
 * register context.
 */
CASSERT(ITRUSTEED_SP_CTX_SIZE == sizeof(sp_ctx_regs_t), \
	assert_spd_sp_regs_size_mismatch);

/*
 * Structure which helps the SPD to maintain the per-cpu state of the SP.
 * 'saved_spsr_el3' - temporary copy to allow S-EL1 interrupt handling when
 *                    the ITRUSTEE has been preempted.
 * 'saved_elr_el3'  - temporary copy to allow S-EL1 interrupt handling when
 *                    the ITRUSTEE has been preempted.
 * 'state'          - collection of flags to track SP state e.g. on/off
 * 'mpidr'          - mpidr to associate a context with a cpu
 * 'c_rt_ctx'       - stack address to restore C runtime context from after
 *                    returning from a synchronous entry into the SP.
 * 'cpu_ctx'        - space to maintain SP architectural state
 * 'saved_itrustee_args' - space to store arguments for ITRUSTEE arithmetic operations
 *                    which will queried using the ITRUSTEE_GET_ARGS SMC by ITRUSTEE.
 * 'sp_ctx'         - space to save the SEL1 Secure Payload(SP) caller saved
 *                    register context after it has been preempted by an EL3
 *                    routed NS interrupt and when a Secure Interrupt is taken
 *                    to SP.
 */
typedef struct itrustee_context {
	uint64_t saved_elr_el3;
	uint32_t saved_spsr_el3;
	uint32_t state;
	uint64_t mpidr;
	uint64_t c_rt_ctx;
	cpu_context_t cpu_ctx;
	uint64_t saved_itrustee_args[ITRUSTEE_NUM_ARGS];
} itrustee_context_t;

typedef struct itrustee_vectors {
	uint32_t yield_smc_entry;
	uint32_t fast_smc_entry;
	uint32_t cpu_on_entry;
	uint32_t cpu_off_entry;
	uint32_t cpu_resume_entry;
	uint32_t cpu_suspend_entry;
	uint32_t sel1_intr_entry;
	uint32_t irq_return_entry;
	uint32_t s4_resume_entry;
	uint32_t s4_suspend_entry;
	uint32_t system_off_entry;
	uint32_t system_reset_entry;
	uint32_t abort_yield_smc_entry;
} itrustee_vectors_t;

typedef struct smc_registers {
	u_register_t x1;
	u_register_t x2;
	u_register_t x3;
	u_register_t x4;
} smc_registers_t;

/* Helper macros to store and retrieve itrustee args from itrustee_context */
#define store_itrustee_args(_itrustee_ctx, _x1, _x2)                           \
	do {                                                   \
		(_itrustee_ctx)->saved_itrustee_args[0] = _x1; \
		(_itrustee_ctx)->saved_itrustee_args[1] = _x2; \
	} while (0)

#define get_itrustee_args(_itrustee_ctx, _x1, _x2)                             \
	do {                                                   \
		_x1 = (_itrustee_ctx)->saved_itrustee_args[0]; \
		_x2 = (_itrustee_ctx)->saved_itrustee_args[1]; \
	} while (0)

/* ITRUSTEED power management handlers */
const spd_pm_ops_t *get_itrusteed_pm(void);

/* Forward declarations */
typedef struct itrustee_vectors itrustee_vectors_t;
itrustee_context_t* get_itrusteed_sp_context(const uint32_t linear_id);
uint64_t get_itrusteed_sp_context_size(void);
itrustee_context_t *get_itrusteed_sp_context_ptr(void);
itrustee_context_t* get_itrusteed_sp_init_context(void);
int64_t get_itrustee_init_context_saved(void);
void set_itrustee_init_context_saved(int64_t itrustee_init_context_saved);
uint64_t get_primary_cpu_mpidr(void);
void set_primary_cpu_mpidr(uint64_t primary_cpu_mpidr_in);
itrustee_vectors_t* get_itrustee_vectors_t(void);
void set_itrustee_vectors_t(itrustee_vectors_t *const itrustee_vectors_tmp);
uint64_t plat_arm_calc_core_pos(uint64_t mpidr);

#endif /* __ASSEMBLY__ */

#endif /* ITRUSTEED_PRIVATE_H */
