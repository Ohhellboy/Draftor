# Draftor Alpha 3.1 · Waveshare firmware

> **[写给开发者的话](DEVELOPER_NOTE.zh-CN.md)**　我在开始这个项目之前没有软件开发经验。如果这份文档有写得不清楚的地方，[欢迎告诉我](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Waveshare%20firmware&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FFIRMWARE_DISTRIBUTION.md%0A%0A)。
>
> **[A note to developers](DEVELOPER_NOTE.md)**　I had no software development experience when I started this project. [Let me know if anything is unclear](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Waveshare%20firmware&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FFIRMWARE_DISTRIBUTION.md%0A%0A).

The Waveshare ESP32-S3-RLCD-4.2 (ST7305, 180°) is this release's firmware target. The [target manifest](../release/alpha3.1/WAVESHARE_RLCD42.json) identifies the App and the three generic startup files. The App has its own SHA-256 and fits either supported 4 MiB App partition. The [device record](ALPHA3_1_VALIDATION.md) describes the actual acceptance and the separate blank-board validation limit.

Firmware and the original Alpha 3 LearningIndex carry their own manifests. The Source ZIP contains the tagged Git tree. The [TF manifest](../release/alpha3.1/TF_RESOURCES.json) identifies the historical dictionary/font asset and the reused Alpha 3 reverse lookup and authentication data. For developer inputs see [EXTERNAL_BUILD_INPUTS](EXTERNAL_BUILD_INPUTS.md).

Bootloader and partition bytes come from the matching toolchain/build. The OTA start data comes from Arduino-ESP32 3.3.11. The independently read-back installed App is byte-identical to the generic build App. Public packages use only build and resource inputs; private board backups, identifiers, keys and user files stay with the operator. The original ELF, linker map and raw build logs are retained locally.

[中文安装指南](INSTALL.zh-CN.md) · [Installation](INSTALL.md) · [来源与许可](RESOURCE_STATUS.md) · [第三方声明](../THIRD_PARTY.md)

[反馈本文](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Waveshare%20firmware&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FFIRMWARE_DISTRIBUTION.md%0A%0A) · [Give feedback on this page](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Waveshare%20firmware&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FFIRMWARE_DISTRIBUTION.md%0A%0A)
