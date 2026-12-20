#!/usr/bin/env -S PYTHONPATH=../../../tools/extract-utils python3
#
# SPDX-FileCopyrightText: The LineageOS Project
# SPDX-License-Identifier: Apache-2.0
#

import struct
from os import path

from extract_utils.fixups_blob import (
    blob_fixup,
    blob_fixups_user_type,
)
from extract_utils.fixups_lib import lib_fixups
from extract_utils.main import (
    ExtractUtils,
    ExtractUtilsModule,
)

def ath10k_firmware_container(ctx, file, file_path, *args, **kwargs):
    """Wrap the stock QCA9377 firmware in an ath10k firmware container.

    The firmware image and its OTP image are kept byte for byte; the
    container only adds what ath10k needs to know about them: a version
    name, the features (ignore the OTP result as linux-firmware does, and
    management frame protection, which this firmware handles), and the
    WMI and HTT interfaces (TLV). The OTP image is extracted first, as
    firmware-sdio-5-otp.bin in the same folder.
    """
    with open(file_path, 'rb') as f:
        image = f.read()
    otp_path = path.join(path.dirname(file_path), 'firmware-sdio-5-otp.bin')
    with open(otp_path, 'rb') as f:
        otp = f.read()

    features = (1 << 7) | (1 << 12)  # IGNORE_OTP_RESULT, MFP_SUPPORT
    ies = [
        (0, b'SM-T585-T580XXS5CTK1-qwlan30'),  # FW_VERSION
        (1, struct.pack('<I', 0)),  # TIMESTAMP
        (2, features.to_bytes(2, 'little')),  # FEATURES
        (3, image),  # FW_IMAGE
        (4, otp),  # OTP_IMAGE
        (5, struct.pack('<I', 4)),  # WMI_OP_VERSION: TLV
        (6, struct.pack('<I', 3)),  # HTT_OP_VERSION: TLV
    ]
    container = bytearray(b'QCA-ATH10K\0\0')
    for ie_type, data in ies:
        container += struct.pack('<II', ie_type, len(data))
        container += data + b'\0' * (-len(data) % 4)

    with open(file_path, 'wb') as f:
        f.write(container)


blob_fixups: blob_fixups_user_type = {
    # HIDL transport and HwBinder are part of libhidlbase on this target.
    'vendor/lib64/libril-gtaxllte.so': blob_fixup().fix_soname(),
    'vendor/bin/hw/rild': blob_fixup()
        .replace_needed('libril.so', 'libril-gtaxllte.so'),
    'vendor/lib64/libsec-ril.so': blob_fixup()
        .replace_needed('libril.so', 'libril-gtaxllte.so')
        .remove_needed('libhidltransport.so')
        .remove_needed('libhwbinder.so'),
    'vendor/lib64/hw/gps.default.so': blob_fixup().fix_soname(),
    'vendor/firmware/ath10k/QCA9377/hw1.0/firmware-sdio-5.bin': blob_fixup()
        .call(ath10k_firmware_container, need_tmp_dir=False),
}  # fmt: skip

module = ExtractUtilsModule(
    'gtaxllte',
    'samsung',
    blob_fixups=blob_fixups,
    namespace_imports=['hardware/samsung'],
    lib_fixups={
        **lib_fixups,
    },
)

if __name__ == '__main__':
    utils = ExtractUtils.device(module)
    utils.run()
