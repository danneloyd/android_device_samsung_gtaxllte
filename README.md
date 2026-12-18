# LineageOS 24.0 device tree for Samsung SM-T585

**Development branch.** [Prepare the Kepler kernel sources](RADIO.md) before building. GPS and LTE are unverified.

Experimental build target for gtaxllte. A local prototype booted Android 17 on the 16 GB SM-T585 rev06 using the upstream SM-T580 LineageOS 24.0 system images and an adapted boot image. Setup, touch, Wi-Fi and ADB worked. SurfaceFlinger reported Mali-T830 with Panfrost. A full source build of this tree is still pending.

A diagnostic recovery adapted from the SM-T580 build booted from BOOT on an SM-T585 rev06 with the factory partition layout. The display, menu, ADB shell and battery readout worked. The diagnostic ramdisk lacked the STMFTS touchscreen module. This tree now requests it for recovery, pending a hardware test.

Use device/samsung/gtaxllte. The shared mainline config retains the upstream name gtaxlwifi_defconfig.
Boot and recovery build the SM-T585 rev06 board description with the Android host dtc. It was recovered from the working [Debian Beta 1.1.1 board](https://github.com/danneloyd/debian-sm-t585/releases/tag/beta-1.1.1). The source configuration selects the mainline vibrator HAL for regulator-haptic. Hardware testing is pending.
Vendor extraction must generate vendor/samsung/gtaxllte from compatible firmware. LTE is blocked on the kernel modem interface. See [radio bring-up](RADIO.md).
The T580 migration checks USERDATA at mmcblk0p22. The tested factory T585 rev06 has USERDATA at mmcblk0p23. The T585 migration tool passed an offline round trip on the factory GPT. The generated GPT was applied to the test tablet from TWRP. The recovery ZIP itself is untested. OTA installation is disabled.

- [Upstream T580 device tree](https://github.com/alessandro-fontana/android_device_samsung_gtaxlwifi)
- [T585 LineageOS 21 reference](https://github.com/Exynos7870-labs/android_device_samsung_gtaxllte/tree/lineage-21)
- [Local manifest](https://github.com/danneloyd/gtaxllte-lineageos)

[Factory partition layout](factory-rev06.tsv) was captured in TWRP on the 16 GB SM-T585 rev06. Sizes are in KiB. Start offsets use 512-byte sectors. The tested eMMC exposes 30,777,344 sectors.
