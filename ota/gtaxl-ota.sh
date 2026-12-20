#!/system/bin/sh
# Read-only SM-T585 rev06 V3 layout check. All units are 512-byte sectors.
set -eu
[ "$1" = check ] || exit 1
check() {
    node=mmcblk0p$2
    [ "$(readlink -f "/dev/block/by-name/$1")" = "/dev/block/$node" ] &&
    [ "$(cat /sys/class/block/$node/start)" = "$3" ] &&
    [ "$(cat /sys/class/block/$node/size)" = "$4" ] ||
    { echo "Unexpected SM-T585 layout at $1" >&2; exit 1; }
}
check BOOT 9 122880 65536
check RECOVERY 10 188416 77824
check super 19 507904 6963200
check CP_DEBUG 22 8003584 10240
check vbmeta 24 8013824 262144
check metadata 25 8275968 32768
check misc 26 8308736 2048
check USERDATA 23 8310784 22452224
