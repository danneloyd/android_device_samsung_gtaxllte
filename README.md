# LineageOS 24.0 device tree for Samsung SM-T585

Experimental build target for gtaxllte. No tested Android image is available.
Use device/samsung/gtaxllte. The shared mainline config retains the upstream name gtaxlwifi_defconfig.
Boot and recovery require exynos7870-gtaxllte-decon.dtb. The upstream kernel currently builds only the Wi-Fi variant.
Vendor extraction must generate vendor/samsung/gtaxllte from compatible firmware. Radio support is pending.
The T580 dynamic partition migration and recovery layout have not been validated on T585. OTA installation is disabled.

- [Upstream T580 device tree](https://github.com/alessandro-fontana/android_device_samsung_gtaxlwifi)
- [T585 LineageOS 21 reference](https://github.com/Exynos7870-labs/android_device_samsung_gtaxllte/tree/lineage-21)
- [Local manifest](https://github.com/danneloyd/gtaxllte-lineageos)
