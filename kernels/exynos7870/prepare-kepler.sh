#!/bin/sh
# SPDX-License-Identifier: Apache-2.0
# Run on a disposable Android kernel worktree before configuring the kernel.
set -eu
here=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
kernel=$(cd "${1:?Linux 7.3 source directory}" && pwd)
ref=${2:?LineageOS 21 Exynos7870 kernel Git directory}
rev=b8027e71ae0ca89719bb9a5fdc23956a9daaf2b4
dest="$kernel/drivers/misc/gtaxl-kepler"
test -f "$kernel/arch/arm64/configs/gtaxlwifi_defconfig"
test -f "$kernel/drivers/misc/Makefile"
test ! -e "$dest" || { echo "Use a clean worktree" >&2; exit 1; }
tmp=$(mktemp -d)
trap 'rm -f "$tmp/fw.hex" "$tmp/gnss_firmware.bin"; rmdir "$tmp"' EXIT
if test -f "$ref"; then
    cp "$ref" "$tmp/fw.hex"
else
    git -C "$ref" show "$rev:firmware/gnss_firmware.bin.ihex" > "$tmp/fw.hex"
fi
"${OBJCOPY:-objcopy}" -I ihex -O binary "$tmp/fw.hex" "$tmp/gnss_firmware.bin"
echo "0ad17f1f2f96699d54d859779910b40cbda0f16d36793cbdfb4f0bfd6bb3ad50  $tmp/gnss_firmware.bin" | sha256sum -c -
cp -R "$here/kepler" "$dest"
install -m 0644 "$tmp/gnss_firmware.bin" "$dest/gnss_firmware.bin"
printf '\nobj-y += gtaxl-kepler/\n' >> "$kernel/drivers/misc/Makefile"

sh "$here/prepare-board.sh" "$kernel"
