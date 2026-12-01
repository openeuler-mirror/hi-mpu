/*
 * Copyright (c) Huawei Technologies Co., Ltd. 2025-2025. All rights reserved.
 * Description: itrusteed global variable handlers
 * Author: MPU Team
 */
#include <itrusteed_private.h>

/* Array to keep track of per-cpu Secure Payload state */
itrustee_context_t g_itrusteed_sp_context[ITRUSTEED_CORE_COUNT];
itrustee_context_t g_itrusteed_sp_init_context;
int64_t g_itrustee_init_context_saved;

#define PRIMARY_CPU_DEFAULT 0xff

/* primary_cpu: which core bring up the teeos */
uint64_t g_primary_cpu_mpidr = PRIMARY_CPU_DEFAULT;

itrustee_vectors_t *g_itrustee_vectors = NULL;

itrustee_context_t *get_itrusteed_sp_context(const uint32_t linear_id)
{
	if (linear_id >= ITRUSTEED_CORE_COUNT)
		return NULL;

	return &g_itrusteed_sp_context[linear_id];
}

uint64_t get_itrusteed_sp_context_size(void)
{
	return sizeof(g_itrusteed_sp_context);
}

itrustee_context_t *get_itrusteed_sp_context_ptr(void)
{
	return g_itrusteed_sp_context;
}

itrustee_context_t *get_itrusteed_sp_init_context(void)
{
	return &g_itrusteed_sp_init_context;
}

int64_t get_itrustee_init_context_saved(void)
{
	return g_itrustee_init_context_saved;
}

void set_itrustee_init_context_saved(const int64_t itrustee_init_context_saved)
{
	g_itrustee_init_context_saved = itrustee_init_context_saved;
}

uint64_t get_primary_cpu_mpidr(void)
{
	return g_primary_cpu_mpidr;
}

void set_primary_cpu_mpidr(const uint64_t primary_cpu_mpidr_in)
{
	g_primary_cpu_mpidr = primary_cpu_mpidr_in;
}

itrustee_vectors_t *get_itrustee_vectors_t(void)
{
	return g_itrustee_vectors;
}

void set_itrustee_vectors_t(itrustee_vectors_t *const itrustee_vectors_tmp)
{
	g_itrustee_vectors = itrustee_vectors_tmp;
}
