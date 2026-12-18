# LineageOS 24.0 device tree for Samsung SM-T585

**Development branch.** [Prepare the Kepler kernel sources](RADIO.md) before building. GPS and LTE are unverified.

Experimental build target for gtaxllte. A local prototype booted Android 17 on the 16 GB SM-T585 rev06 using the upstream SM-T580 LineageOS 24.0 system images and an adapted boot image. Setup, touch, Wi-Fi and ADB worked. SurfaceFlinger reported Mali-T830 with Panfrost. A full source build of this tree is still pending.

A diagnostic recovery adapted from the SM-T580 build booted from BOOT on an SM-T585 rev06 with the factory partition layout. The display, menu, ADB shell and battery readout worked. The diagnostic ramdisk lacked the STMFTS touchscreen module. This tree now requests it for recovery, pending a hardware test.

Use device/samsung/gtaxllte. The shared mainline config retains the upstream name gtaxlwifi_defconfig.
Boot and recovery use the kernel-built exynos7870-gtaxllte-decon.dtb.
It includes the original SM-T580 DECON board and adds the T585 identity,
SS315AP modem, Kepler GNSS and SM5703 LDO2 haptics. Build the kernel and
its modules together. The original T580 vendor modules are version-specific.
