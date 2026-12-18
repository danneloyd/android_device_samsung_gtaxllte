#!/bin/sh
# SPDX-License-Identifier: GPL-2.0-only
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
kernel=$(cd "${1:?kernel tree required}" && pwd)
dt="$kernel/arch/arm64/boot/dts/exynos"
test -f "$dt/exynos7870-gtaxlwifi-decon.dts"
test -d "$kernel/drivers/misc/gtaxl-kepler"
install -m 644 "$here/exynos7870-gtaxllte-decon.dts" "$here/ss315ap.dtsi" "$dt/"
install -m 644 "$here/kepler/Kbuild" "$here/kepler/sm5703-ldo2.c" "$kernel/drivers/misc/gtaxl-kepler/"
if ! grep -q 'exynos7870-gtaxllte-decon.dtb' "$dt/Makefile"; then
    sed -i '/exynos7870-gtaxlwifi-decon.dtb$/a dtb-$(CONFIG_ARCH_EXYNOS) += exynos7870-gtaxllte-decon.dtb' "$dt/Makefile"
fi
grep -q 'exynos7870-gtaxllte-decon.dtb' "$dt/Makefile"
core="$kernel/drivers/mfd/sm5703.c"
if ! grep -q '"sm5703-ldo2"' "$core"; then
    sed -i '/^static const struct mfd_cell sm5703_cells\[\] = {/a\	MFD_CELL_OF("sm5703-ldo2", NULL, NULL, 0, 0, "siliconmitus,sm5703-ldo2"),' "$core"
fi
grep -q 'MFD_CELL_OF("sm5703-ldo2"' "$core"
