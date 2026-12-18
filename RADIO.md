# SM-T585 radio bring-up

The original on-device prototype runs a Wi-Fi tablet product. The device tree reserves 120 MiB starting at 0xb0000000 for the modem. No Samsung modem transport is bound there. The first boot exposed no umts_boot0 or umts_ipc0 devices.

## Experimental branch: Kepler and SIPC

The installed SM-T580 prototype advertised Broadcom BCM4752. Its GPS power helper failed at boot and neither ttySAC0 nor gnss_ipc existed. The [T585 LineageOS 21 kernel](https://github.com/Exynos7870-labs/android_kernel_samsung_exynos7870/tree/b8027e71ae0ca89719bb9a5fdc23956a9daaf2b4/drivers/misc/gnss_if) uses Samsung Kepler. This branch adapts that driver, MCU IPC and CP shared-memory code to Linux 7.3.9. The original Samsung source notices are retained. The GNSS memory window is 4 MiB at 0xb7c00000. The radio DT includes ss315ap.dtsi to enable the CP mailbox, reserved memory and 19 SIPC endpoints. Probe waits for the PMU, mailbox and validated memory windows.

### Development status

Use the manifest repository's tools/prepare-739.sh on a fresh checkout. Source the radio files and GPS binaries from [the T585 vendor tree](https://github.com/Exynos7870-labs/android_vendor_samsung_gtaxllte/tree/e04b985579688dd9359cd83ecc518250f532c374/proprietary/vendor). Keep the original binary contents and PEM line endings.

The ARM64 GCC test build links the modem, Kepler GNSS and regulator haptics into Image. The product selects Contacts, Dialer, Messaging, SIM Toolkit, APNs and the Samsung arm64 RIL. The HIDL 1.4 path exists in Android 17 telephony. Its AIDL compatibility service expects 1.5, so it cannot wrap this library directly.

This is a development tree. Before flashing, validate the vendor ABI, VINTF level 7, SELinux, CP boot daemon, modem firmware path and EFS handling. Preserve RADIO, EFS, CPEFS and CP_DEBUG. Check satellite acquisition, haptics, SIM detection, data, SMS and voice on hardware. OTA installation is still gated.
