/* SPDX-License-Identifier: GPL-2.0-only */
#pragma once
#include <linux/arm-smccc.h>
static inline int exynos_smc(unsigned long fn, unsigned long a, unsigned long b, unsigned long c)
{
	struct arm_smccc_res res;
	arm_smccc_smc(fn, a, b, c, 0, 0, 0, 0, &res);
	return (int)res.a0;
}
