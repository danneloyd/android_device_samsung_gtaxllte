/*
 * Copyright (C) 2014 Samsung Electronics Co.Ltd
 * http://www.samsung.com
 *
 * Shared memory driver
 *
 * This program is free software; you can redistribute  it and/or modify it
 * under  the terms of  the GNU General  Public License as published by the
 * Free Software Foundation;  either version 2 of the  License, or (at your
 * option) any later version.
*/

#include <linux/io.h>
#include <linux/sizes.h>
#include <linux/platform_device.h>
#include <linux/module.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/dma-mapping.h>
#include <linux/slab.h>
#include <linux/shm_ipc.h>
#include <linux/of_reserved_mem.h>

static struct shm_plat_data {
	unsigned long p_addr;
	unsigned t_size;
	unsigned ipc_off;
	unsigned ipc_size;

	unsigned long p_sysram_addr;
	unsigned t_sysram_size;
} pdata;

unsigned long shm_get_phys_base(void)
{
	return pdata.p_addr;
}

unsigned shm_get_phys_size(void)
{
	return pdata.t_size;
}

unsigned long shm_get_sysram_base(void)
{
	return pdata.p_sysram_addr;
}

unsigned shm_get_sysram_size(void)
{
	return pdata.t_sysram_size;
}

unsigned shm_get_boot_size(void)
{
	return pdata.ipc_off;
}

unsigned shm_get_ipc_rgn_offset(void)
{
	return pdata.ipc_off;
}

unsigned shm_get_ipc_rgn_size(void)
{
	return pdata.ipc_size;
}

int shm_get_security_param3(unsigned long mode, u32 main_size, unsigned long *param)
{
	int ret = 0;

	switch (mode) {
	case 0: /* CP_BOOT_MODE_NORMAL */
		*param = main_size;
		break;
	case 1: /* CP_BOOT_MODE_DUMP */
#ifdef CP_NONSECURE_BOOT
		*param = pdata.p_addr;
#else
		*param = pdata.p_addr + pdata.ipc_off;
#endif
		break;
	case 2: /* CP_BOOT_RE_INIT */
		*param = 0;
		break;
	default:
		pr_info("%s: Invalid sec_mode(%lu)\n", __func__, mode);
		ret = -EINVAL;
		break;
	}

	return ret;
}

int shm_get_security_param2(unsigned long mode, u32 bl_size, unsigned long *param)
{
	int ret = 0;

	switch (mode) {
	case 0: /* CP_BOOT_MODE_NORMAL */
	case 1: /* CP_BOOT_MODE_DUMP */
		*param = bl_size;
		break;
	case 2: /* CP_BOOT_RE_INIT */
		*param = 0;
		break;
	default:
		pr_info("%s: Invalid sec_mode(%lu)\n", __func__, mode);
		ret = -EINVAL;
		break;
	}

	return ret;
}

void __iomem *shm_request_region(unsigned long sh_addr, unsigned size)
{
	if (pdata.p_sysram_addr && sh_addr == pdata.p_sysram_addr &&
	    size == pdata.t_sysram_size && size == SZ_4K)
		return ioremap_wc(sh_addr, size);
	if (!pdata.p_addr || !size || sh_addr < pdata.p_addr ||
	    size > pdata.t_size || sh_addr - pdata.p_addr > pdata.t_size - size)
		return NULL;
	return ioremap_wc(sh_addr, size);
}

void __iomem *shm_get_boot_region(void)
{
	return shm_request_region(pdata.p_addr, pdata.ipc_off);
}

void __iomem *shm_get_ipc_region(void)
{
	return shm_request_region(pdata.p_addr + pdata.ipc_off,
			pdata.t_size - pdata.ipc_off);
}

void shm_release_region(void *v_addr)
{
	iounmap(v_addr);
}

static bool cp_reserved_region(struct device_node *np, int index,
			       phys_addr_t base, phys_addr_t size)
{
	struct device_node *region = of_parse_phandle(np, "memory-region", index);
	struct reserved_mem *rmem;
	bool ok;

	if (!region)
		return false;
	rmem = of_reserved_mem_lookup(region);
	ok = rmem && of_property_read_bool(region, "no-map") &&
	     rmem->base == base && rmem->size == size;
	of_node_put(region);
	return ok;
}

static int shm_probe(struct platform_device *pdev)
{
	struct device_node *np = pdev->dev.of_node;
	u32 offset, size;

	if (!cp_reserved_region(np, 0, 0xb0000000, 0x7800000) ||
	    !cp_reserved_region(np, 1, 0xaffff000, 0x1000) ||
	    of_property_read_u32(np, "shmem,ipc_offset", &offset) ||
	    of_property_read_u32(np, "shmem,ipc_size", &size) ||
	    offset != 0x7400000 || size != SZ_4M)
		return -EINVAL;
	pdata.t_size = 0x7800000;
	pdata.p_sysram_addr = 0xaffff000;
	pdata.t_sysram_size = 0x1000;
	pdata.ipc_off = offset;
	pdata.ipc_size = size;
	pdata.p_addr = 0xb0000000;
	return 0;
}

static const struct of_device_id exynos_shm_dt_match[] = {
		{ .compatible = "samsung,exynos7870-shm_ipc", },
		{},
};
MODULE_DEVICE_TABLE(of, exynos_shm_dt_match);

static struct platform_driver shmem_driver = {
	.probe		= shm_probe,
	.driver		= {
		.name = "shm_ipc",
		.owner = THIS_MODULE,
		.of_match_table = of_match_ptr(exynos_shm_dt_match),
		.suppress_bind_attrs = true,
	},
};
module_platform_driver(shmem_driver);

MODULE_DESCRIPTION("");
MODULE_AUTHOR("");
MODULE_LICENSE("GPL");
