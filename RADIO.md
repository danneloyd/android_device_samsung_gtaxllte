# SM-T585 radio bring-up

The prototype runs a Wi-Fi tablet product. The device tree reserves 120 MiB starting at 0xb0000000 for the modem. No Samsung modem transport is bound there. The first boot exposed no umts_boot0 or umts_ipc0 devices.

## Experimental branch: Kepler and SIPC

The installed SM-T580 prototype advertised Broadcom BCM4752. Its GPS power helper failed at boot and neither ttySAC0 nor gnss_ipc existed. The [T585 LineageOS 21 kernel](https://github.com/Exynos7870-labs/android_kernel_samsung_exynos7870/tree/b8027e71ae0ca89719bb9a5fdc23956a9daaf2b4/drivers/misc/gnss_if) uses Samsung Kepler. This branch adapts that driver, MCU IPC and CP shared-memory code to Linux 7.3.8. The original Samsung source notices are retained. The GNSS memory window is 4 MiB at 0xb7c00000. CP shared memory and its mailbox remain disabled until secure modem boot, power control and SIPC are ready.

### Preparing a source build

Use a fresh disposable 7.3.8 kernel tree. Before configuring the kernel run this once from the Android source root with the LineageOS 21 reference repository available locally.

```sh
sh device/samsung/gtaxllte/kernels/exynos7870/prepare-kepler.sh   kernel/mainline/exynos7870-mainline /path/to/android_kernel_samsung_exynos7870
```

The script verifies the Kepler startup image and stages it for CONFIG_EXTRA_FIRMWARE. It modifies the kernel worktree. The image is not included in this repository. For the GPS subset of proprietary-files.txt use the unmodified Git blobs from [the T585 vendor tree](https://github.com/Exynos7870-labs/android_vendor_samsung_gtaxllte/tree/e04b985579688dd9359cd83ecc518250f532c374/proprietary/vendor). Preserve PEM line endings. The standalone GPS configuration keeps the existing RIL stub until cellular services are available.

### Validation boundary

Cross-compiled the GNSS, mailbox, shared-memory, firmware and regulator-haptic objects with GCC for arm64 using a local 7.3.8 kernel and configuration derived from the Android prototype. Linked a relocatable IPC/GNSS object. Compiled the DTB and checked GNSS memory and PMU references. The full Android kernel, HAL, SELinux policy, satellite reception, radio and haptic feedback still need integration tests. Do not flash this development branch.

## Dependencies in bring-up order

1. Port the SS315AP power, reset, mailbox and shared-memory support to the Exynos 7870 mainline kernel. Check interrupt mappings and reserved memory against rev06 before enabling the CP. The [LineageOS 21 board description](https://github.com/Exynos7870-labs/android_kernel_samsung_exynos7870/blob/b8027e71ae0ca89719bb9a5fdc23956a9daaf2b4/arch/arm64/boot/dts/modem-ss315ap-pdata.dtsi) uses the SS310AP controller family and SIPC 5.0. The [downstream driver](https://github.com/Exynos7870-labs/android_kernel_samsung_exynos7870/tree/b8027e71ae0ca89719bb9a5fdc23956a9daaf2b4/drivers/misc/modem_v1) implements the character devices and rmnet interfaces.
2. Verify umts_boot0, umts_ipc0, umts_rfs0 and rmnet0. Check the RADIO link and EFS mounts before starting cbd. The [old service](https://github.com/Exynos7870-labs/android_device_samsung_gtaxllte/blob/9e18b80c445fca7352a1daf85427735b21e6a22f/rootdir/init.baseband.rc) uses 13540000.dwmmc0 while this kernel uses 13540000.mmc. Preserve RADIO, EFS, CPEFS and CP_DEBUG.
3. Validate the [Samsung radio libraries](https://github.com/Exynos7870-labs/android_device_samsung_gtaxllte/blob/9e18b80c445fca7352a1daf85427735b21e6a22f/proprietary-files.txt) against Android 17. The previous stack registered HIDL IRadio 1.4 and IRadioConfig 1.1. Check VINTF compatibility, linker dependencies and SELinux before selecting a telephony product.
4. Test SIM detection, mobile data, airplane mode and suspend on hardware. Keep emergency calls and voice support unclaimed until independently verified.
