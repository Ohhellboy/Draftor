# Waveshare Alpha 3 qualification / 实机验收

> **[写给开发者的话](DEVELOPER_NOTE.zh-CN.md)**　我在开始这个项目之前没有软件开发经验。如果这份文档有写得不清楚的地方，[欢迎告诉我](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Waveshare%20Alpha%203%20qualification%20%2F%20%E5%AE%9E%E6%9C%BA%E9%AA%8C%E6%94%B6&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FALPHA3_VALIDATION.md%0A%0A)。
>
> **[A note to developers](DEVELOPER_NOTE.md)**　I had no software development experience when I started this project. [Let me know if anything is unclear](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Waveshare%20Alpha%203%20qualification%20%2F%20%E5%AE%9E%E6%9C%BA%E9%AA%8C%E6%94%B6&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FALPHA3_VALIDATION.md%0A%0A).

The released ESP32-S3 application is 4,021,152 bytes, SHA-256 `165782a52c59f677579f92a0b35e950eed5f041df349813c37bff1e9ad5680bd`. The target is the Waveshare ESP32-S3-RLCD-4.2 with ST7305 and 180° rotation. [Firmware manifest](../release/alpha3/WAVESHARE_RLCD42.json)

| 检查 / Check | 结果 / Result |
| --- | --- |
| 兼容更新 / Compatible update | Same-board identity, live partition table and OTA selection checked. Verified backup before writing the active App. A separate readback matched the distributed App byte for byte. Flash outside the active slot and saved pairing data matched the pre-install backup. |
| 普通写作 / Normal writing | After a normal boot, the operator entered English and Chinese text using one registered keyboard and observed “已保存，已连接”. No slot or attempt number appeared. The operator accepted this exact App. |
| 键盘轮换 / Keyboard rotation | Three registered keyboards previously entered text and switched on the R3 BLE baseline. The subsequent HUD edit removed the visible numbers. The final build changed the SDK source-path mapping at compile time. The exact final App received the single-keyboard writing check above. |
| 全新空板 / Fresh empty board | Installer orchestration tested offline for the fresh and both active-slot update paths. The three generic startup files match the preceding public Waveshare distribution. Physical blank-board first installation remains untested. |
| 资源 / Resources | Verified the 14 pinned format4 files and body font from the historical asset. The two generic learning files match the compiled relation digest and Merkle root and can be regenerated from the public inputs. |

[安装](INSTALL.zh-CN.md) · [Installation](INSTALL.md) · [资源清单](../release/alpha3/TF_RESOURCES.json)

[反馈本文](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Waveshare%20Alpha%203%20qualification%20%2F%20%E5%AE%9E%E6%9C%BA%E9%AA%8C%E6%94%B6&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FALPHA3_VALIDATION.md%0A%0A) · [Give feedback on this page](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Waveshare%20Alpha%203%20qualification%20%2F%20%E5%AE%9E%E6%9C%BA%E9%AA%8C%E6%94%B6&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FALPHA3_VALIDATION.md%0A%0A)
