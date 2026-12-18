# SM-T585 radio bring-up

The prototype runs a Wi-Fi tablet product. The device tree reserves 120 MiB starting at 0xb0000000 for the modem. No Samsung modem transport is bound there. The first boot exposed no umts_boot0 or umts_ipc0 devices.

## Dependencies in bring-up order

1. Port the SS315AP power, reset, mailbox and shared-memory support to the Exynos 7870 mainline kernel. Check interrupt mappings and reserved memory against rev06 before enabling the CP. The [LineageOS 21 board description](https://github.com/Exynos7870-labs/android_kernel_samsung_exynos7870/blob/b8027e71ae0ca89719bb9a5fdc23956a9daaf2b4/arch/arm64/boot/dts/modem-ss315ap-pdata.dtsi) uses the SS310AP controller family and SIPC 5.0. The [downstream driver](https://github.com/Exynos7870-labs/android_kernel_samsung_exynos7870/tree/b8027e71ae0ca89719bb9a5fdc23956a9daaf2b4/drivers/misc/modem_v1) implements the character devices and rmnet interfaces.
2. Verify umts_boot0, umts_ipc0, umts_rfs0 and rmnet0. Check the RADIO link and EFS mounts before starting cbd. The [old service](https://github.com/Exynos7870-labs/android_device_samsung_gtaxllte/blob/9e18b80c445fca7352a1daf85427735b21e6a22f/rootdir/init.baseband.rc) uses 13540000.dwmmc0 while this kernel uses 13540000.mmc. Preserve RADIO, EFS, CPEFS and CP_DEBUG.
3. Validate the [Samsung radio libraries](https://github.com/Exynos7870-labs/android_device_samsung_gtaxllte/blob/9e18b80c445fca7352a1daf85427735b21e6a22f/proprietary-files.txt) against Android 17. The previous stack registered HIDL IRadio 1.4 and IRadioConfig 1.1. Check VINTF compatibility, linker dependencies and SELinux before selecting a telephony product.
4. Test SIM detection, mobile data, airplane mode and suspend on hardware. Keep emergency calls and voice support unclaimed until independently verified.
