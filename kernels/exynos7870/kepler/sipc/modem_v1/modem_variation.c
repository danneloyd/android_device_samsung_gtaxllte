/*
 * Copyright (C) 2010 Samsung Electronics.
 *
 * This software is licensed under the terms of the GNU General Public
 * License version 2, as published by the Free Software Foundation, and
 * may be copied, distributed, and modified under those terms.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 */

#include "modem_variation.h"

int call_modem_init_func(struct modem_ctl *mc, struct modem_data *pdata)
{
	if (pdata->modem_type != SEC_SS310AP)
		return -ENODEV;
	return ss310ap_init_modemctl_device(mc, pdata);
}

struct link_device *call_link_init_func(struct platform_device *pdev,
				       enum modem_link link_type)
{
	if (link_type != LINKDEV_SHMEM)
		return NULL;
	return shmem_create_link_device(pdev);
}
