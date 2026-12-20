// SPDX-License-Identifier: GPL-2.0-only
/*
 * Exynos7870 MODAPIF priorities from Samsung's bts-exynos7870.c and
 * cal_bts7870.c (LineageOS 21 b8027e71ae0c). Only the two radio ports;
 * leave the global DREX timeout table and other masters alone.
 */
#include <linux/init.h>
#include <linux/of.h>
#include <linux/regmap.h>
#include <linux/soc/samsung/exynos-pmu.h>
#include <linux/suspend.h>

#define CP_QOS_CON	0x078
#define GNSS_QOS_CON	0x0b8
#define PORT_MASK	(GENMASK(19, 16) | GENMASK(11, 8) | BIT(0))
#define PORT_QOS(p)	(((p) << 16) | ((p) << 8) | BIT(0))

static int gtaxllte_set_qos(void)
{
	static const struct {
		unsigned int reg, target;
	} port[] = {
		{ CP_QOS_CON, PORT_QOS(0xd) },
		{ GNSS_QOS_CON, PORT_QOS(0x4) },
	};
	unsigned int old[ARRAY_SIZE(port)], val;
	struct regmap *map = exynos_get_pmu_regmap();
	int i, ret;

	if (IS_ERR(map))
		return PTR_ERR(map);
	if (!map)
		return -ENODEV;

	for (i = 0; i < ARRAY_SIZE(port); i++) {
		ret = regmap_read(map, port[i].reg, &old[i]);
		if (ret)
			return ret;
		/* Accept only the observed reset fields or the Samsung setting. */
		val = old[i] & PORT_MASK;
		if (val != 0x40400 && val != port[i].target)
			return -EUCLEAN;
	}

	for (i = 0; i < ARRAY_SIZE(port); i++) {
		ret = regmap_update_bits(map, port[i].reg, PORT_MASK, port[i].target);
		if (ret)
			goto undo;
		ret = regmap_read(map, port[i].reg, &val);
		if (ret)
			goto undo;
		if ((val & PORT_MASK) != port[i].target) {
			ret = -EIO;
			goto undo;
		}
	}
	return 0;

undo:
	for (; i >= 0; i--)
		if (regmap_update_bits(map, port[i].reg, PORT_MASK, old[i]))
			pr_err("gtaxllte: cannot restore MODAPIF %#x\n", port[i].reg);
	return ret;
}

static int gtaxllte_qos_resume(struct notifier_block *nb, unsigned long event,
			       void *unused)
{
	if (event == PM_POST_SUSPEND) {
		int ret = gtaxllte_set_qos();

		if (ret)
			pr_warn_ratelimited("gtaxllte: MODAPIF resume failed: %d\n", ret);
	}
	return NOTIFY_DONE;
}

static struct notifier_block gtaxllte_qos_nb = {
	.notifier_call = gtaxllte_qos_resume,
};

static int __init gtaxllte_qos_init(void)
{
	int ret;

	if (!of_machine_is_compatible("samsung,gtaxllte"))
		return 0;
	ret = gtaxllte_set_qos();
	if (ret) {
		pr_warn("gtaxllte: MODAPIF setup failed: %d\n", ret);
		return ret;
	}
	pr_info("gtaxllte: MODAPIF CP and GNSS QoS verified\n");
	return register_pm_notifier(&gtaxllte_qos_nb);
}
/* After DT population, before Kepler mailbox and radio probes. */
device_initcall(gtaxllte_qos_init);
