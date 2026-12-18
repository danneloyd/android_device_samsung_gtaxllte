// SPDX-License-Identifier: GPL-2.0-only
/* SM-T585 motor supply. Selector values from Samsung's SM5703 regulator. */
#include <linux/mfd/sm5703.h>
#include <linux/module.h>
#include <linux/platform_device.h>
#include <linux/regmap.h>
#include <linux/regulator/driver.h>
#include <linux/regulator/of_regulator.h>

static const unsigned int ldo2_uv[] = {
	1500000, 1800000, 2600000, 2800000,
	3000000, 3300000, 3300000, 3300000,
};

static const struct regulator_ops ldo2_ops = {
	.enable = regulator_enable_regmap,
	.disable = regulator_disable_regmap,
	.is_enabled = regulator_is_enabled_regmap,
	.get_voltage_sel = regulator_get_voltage_sel_regmap,
	.set_voltage_sel = regulator_set_voltage_sel_regmap,
	.list_voltage = regulator_list_voltage_table,
};

static const struct regulator_desc ldo2_desc = {
	.name = "sm5703-ldo2",
	.type = REGULATOR_VOLTAGE,
	.owner = THIS_MODULE,
	.ops = &ldo2_ops,
	.volt_table = ldo2_uv,
	.n_voltages = ARRAY_SIZE(ldo2_uv),
	.vsel_reg = SM5703_REG_LDO2,
	.vsel_mask = GENMASK(2, 0),
	.enable_reg = SM5703_REG_LDO2,
	.enable_mask = BIT(3),
};

static int sm5703_ldo2_probe(struct platform_device *pdev)
{
	struct device *dev = &pdev->dev;
	struct regulator_config cfg = {
		.dev = dev,
		.of_node = dev->of_node,
		.regmap = dev_get_regmap(dev->parent, NULL),
	};

	if (!cfg.of_node || !cfg.regmap)
		return -ENODEV;

	cfg.init_data = of_get_regulator_init_data(dev, cfg.of_node, &ldo2_desc);
	if (!cfg.init_data)
		return -EINVAL;

	return PTR_ERR_OR_ZERO(devm_regulator_register(dev, &ldo2_desc, &cfg));
}

static struct platform_driver sm5703_ldo2_driver = {
	.driver.name = "sm5703-ldo2",
	.probe = sm5703_ldo2_probe,
};
module_platform_driver(sm5703_ldo2_driver);

MODULE_LICENSE("GPL");
