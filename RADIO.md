# SM-T585 radio and GNSS

The current build starts the Samsung RIL, modem loader and Kepler GNSS stack automatically. LTE data, SMS and call playback were tested on the 16 GB rev06. Outdoor GNSS lock is unconfirmed. See [the release project](https://github.com/danneloyd/gtaxllte-lineageos) for current status and sources.

## Historical bring-up notes

The notes below describe earlier experiments. Service flags and manual commands are obsolete. Do not use them as setup instructions.


The original on-device prototype runs a Wi-Fi tablet product. The device tree reserves 120 MiB starting at 0xb0000000 for the modem. No Samsung modem transport is bound there. The first boot exposed no umts_boot0 or umts_ipc0 devices.

## Experimental branch: Kepler and SIPC

The installed SM-T580 prototype advertised Broadcom BCM4752. Its GPS power helper failed at boot and neither ttySAC0 nor gnss_ipc existed. The [T585 LineageOS 21 kernel](https://github.com/Exynos7870-labs/android_kernel_samsung_exynos7870/tree/b8027e71ae0ca89719bb9a5fdc23956a9daaf2b4/drivers/misc/gnss_if) uses Samsung Kepler. The current tree targets Linux 7.3.10 with the Kepler driver, MCU IPC and CP shared-memory support. The original Samsung source notices are retained. The GNSS memory window is 4 MiB at 0xb7c00000. The radio DT includes ss315ap.dtsi to enable the CP mailbox, reserved memory and 19 SIPC endpoints. Probe waits for the PMU, mailbox and validated memory windows.

### Development status

Use the manifest repository's tools/prepare-7310.sh on a fresh checkout. Source the radio files and GPS binaries from [the T585 vendor tree](https://github.com/Exynos7870-labs/android_vendor_samsung_gtaxllte/tree/e04b985579688dd9359cd83ecc518250f532c374/proprietary/vendor). Keep the original binary contents and PEM line endings.

The ARM64 GCC test build links the modem, Kepler GNSS and regulator haptics into Image. The product selects Contacts, Dialer, Messaging, SIM Toolkit, APNs and the Samsung arm64 RIL. The HIDL 1.4 path exists in Android 17 telephony. Its AIDL compatibility service expects 1.5, so it cannot wrap this library directly.

## Test 10 on SM-T585 rev06

The T585 image includes the Samsung RIL and CBD as disabled, one-shot
services in debug builds. EFS is not mounted automatically. During a
supervised read-only EFS test, the RIL signaled NV readiness and CBD
received A00D and AF00. The last CP trace was ss310ap_boot_off, followed
by an MMC latency warning and a reboot. There was no recorded PHONE_START
or SIM detection. Do not enable automatic starts.

The S-BOOT ECT parser reported 17/17/7/4 levels for CL0/CL1/MIF/INT.
CPU requests are limited to exposed OPPs. Bus votes are diagnostic only.
The optional legacy packed table properties are absent in Test 10.
Keep radio testing separate from GNSS, whose gpsd is disabled pending a
Kepler startup fix. The handheld audio policy has no explicit cellular
voice route. Neither voice nor SMS nor mobile data has been validated.

The full test installer checks the migrated rev06 layout. It does not
perform partition migration or addon backup. Test 01 through Test 11 share
one build timestamp. A published OTA needs a newer product build and
a compatible signed package before updating the feed.

## Test 11 changes and limits

The SM-T585 board restores Samsung's legacy AP/MIF/INT tables. The packed
request remains diagnostic only. The driver now checks mailbox setup and
the DRAM handoff mapping, copies the 2 KiB boot parameters with I/O accessors
and orders the write before CP release. None of these changes proves that
the CP reaches PHONE_START. Check that event before investigating SIM PIN
or mobile data. Keep EFS read-only and both radio services manual.

On Test 10 Kepler repeatedly faulted at PC 0x00201f50 shortly after reset
release. Test 11 resets completions before GNSS commands, handles interrupted
waits and failed power/reset operations, and fixes the false error after a
successful fault report. gpsd remains disabled and now runs as an init
oneshot. This prevents init restarts, not retries inside gpsd itself.

The ALSA card model now matches audio.gtaxllte.xml. This does not add
a modem voice path. Verify media playback separately from telephony.

## Test 12: shared PMIC bus

The Galaxy A3 (2017) and SM-T585 European board descriptions in the
Exynos7870-labs 3.18 tree both include modem-ss315ap-pdata.dtsi.
The shared HSI2C0 bus is now handled by the hardware batcher (SPI 372)
on the T585. Keep the controller interrupt (SPI 371) as the first DT
entry. The driver uses its own high-speed timing for the PMIC bus.

Sources: [I2C driver](https://github.com/a3y17lte-mainline/kernel_samsung_exynos7870/commit/a3007390e41f480463a9a17c87706a73278e663c)
and [device tree](https://github.com/a3y17lte-mainline/kernel_samsung_exynos7870/commit/2ac679571838a2caf75c90706f7aaf1e525d9805).
This is a board-local opt-in. The modem ABI, RIL, CBD, GNSS and radio
firmware are unchanged from Test 11. No modem autostart. Confirm PMIC,
RTC and regulator access and check for batcher timeouts before CP tests.

## Test 13: experimental circuit-switched call audio and GNSS diagnostics

Apply manifest patches/external_tinyhal/0002 after 0001 when building.
The named streams in audio.gtaxllte.xml are used on AUDIO_MODE_IN_CALL.
Test both directions, mute, call end and return to normal media. Start
at low volume on speaker. Bluetooth SCO and VoLTE are not implemented.
The CP still needs manual startup. Do not start it during boot.

References: [Samsung RT5659 routes](https://github.com/Exynos7870-labs/android_device_samsung_gtaxl-common/blob/HEAD/configs/audio/mixer_paths.xml)
and [A3 S1402X mixer](https://github.com/a3y17lte-mainline/kernel_samsung_exynos7870/blob/b3e872e92c5b9f6543274f7becff1afc92e562f3/sound/soc/samsung/exynos7870-audmixer.c).
Kepler clears its 2 MiB staging region before hibernation image upload,
following [J7 remoteproc](https://github.com/deadman96385/linux_kernel_exynos7870/commit/de0d6ef1bb17fa55ba3dc3df02edbd254ed79704).
The later gpsd firmware handoff still needs validation. No location fix claimed.
