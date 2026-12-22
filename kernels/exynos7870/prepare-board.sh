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
install -m 644 "$here/kepler/modapif-qos.c" "$kernel/drivers/misc/gtaxl-kepler/"
if ! grep -q 'exynos7870-gtaxllte-decon.dtb' "$dt/Makefile"; then
    sed -i '/exynos7870-gtaxlwifi-decon.dtb$/a dtb-$(CONFIG_ARCH_EXYNOS) += exynos7870-gtaxllte-decon.dtb' "$dt/Makefile"
fi
grep -q 'exynos7870-gtaxllte-decon.dtb' "$dt/Makefile"
core="$kernel/drivers/mfd/sm5703.c"
# Android labels charger.1.auto and flash.2.auto. Keep both original IDs.
# Also handle a worktree previously staged with LDO2 before the charger.
grep -q '^[[:space:]]*"siliconmitus,sm5703-flash"),$' "$core"
sed -i -e '/MFD_CELL_OF("sm5703-ldo2"/d' \
       -e '/^[[:space:]]*"siliconmitus,sm5703-flash"),$/a\	MFD_CELL_OF("sm5703-ldo2", NULL, NULL, 0, 0, "siliconmitus,sm5703-ldo2"),' "$core"
test "$(grep -c 'MFD_CELL_OF("sm5703-ldo2"' "$core")" = 1

# Apply the SM-T585 PMIC setup once, including on a previously staged tree.
seq_patch="$here/gtaxllte-cp-sequence.patch"
if ! git -C "$kernel" apply --reverse --check "$seq_patch" 2>/dev/null; then
    git -C "$kernel" apply "$seq_patch"
fi

# Only the LTE board opts in to shared PMIC bus arbitration.
batch_patch="$here/gtaxllte-batcher.patch"
if ! git -C "$kernel" apply --reverse --check "$batch_patch" 2>/dev/null; then
    git -C "$kernel" apply "$batch_patch"
fi

voice_patch="$here/gtaxllte-voice.patch"
if ! git -C "$kernel" apply --reverse --check "$voice_patch" 2>/dev/null; then
    git -C "$kernel" apply "$voice_patch"
fi

# USB host power, shared torch and the loader-gated T585 CPU level.
usb_cpu_patch="$here/gtaxllte-usb-cpu.patch"
if ! git -C "$kernel" apply --reverse --check "$usb_cpu_patch" 2>/dev/null; then
    git -C "$kernel" apply "$usb_cpu_patch"
fi
