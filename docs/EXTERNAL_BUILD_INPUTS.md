# Alpha 3.1 external build inputs / 构建输入

> **[写给开发者的话](DEVELOPER_NOTE.zh-CN.md)**　我在开始这个项目之前没有软件开发经验。如果这份文档有写得不清楚的地方，[欢迎告诉我](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Alpha%203.1%20external%20build%20inputs%20%2F%20%E6%9E%84%E5%BB%BA%E8%BE%93%E5%85%A5&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FEXTERNAL_BUILD_INPUTS.md%0A%0A)。
>
> **[A note to developers](DEVELOPER_NOTE.md)**　I had no software development experience when I started this project. [Let me know if anything is unclear](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Alpha%203.1%20external%20build%20inputs%20%2F%20%E6%9E%84%E5%BB%BA%E8%BE%93%E5%85%A5&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FEXTERNAL_BUILD_INPUTS.md%0A%0A).

The [input list](../EXTERNAL_INPUTS.json) records the exact repository-relative destination, size and SHA-256 for each of the 11 non-Git build inputs. All 11 were compared byte for byte with the publicly available [Alpha 2.1 BuildInputs ZIP](https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.2.1/Draftor_v0.1.0-alpha.2.1_BuildInputs.zip). The ZIP is 470,993,697 bytes and its SHA-256 is `666edd63bcda953c71754e858526743d2f709cb0c784c65fc9a7071b4f9bf49e`. Extract it and use the command in [BUILD.md](BUILD.md).

11 项编译输入含字形表、五笔表、字体配套资料和固定 TinyUSB 组件。核对压缩包后，使用包内 `BuildInputs/inputs/`。这些材料沿用历史资产与各自的来源、署名和使用条件。本批不另上传独立可复用的 MiSans 表、原字体或许可仍有未决项的构建包。[字体分发说明](FONT_DISTRIBUTION.md) · [资源许可记录](RESOURCE_STATUS.md) · [第三方声明](../THIRD_PARTY.md)

TF 运行资源使用[单独清单](../release/alpha3.1/TF_RESOURCES.json)。其中两份 format 301 索引由三种输入方案的通用词条位置生成，匹配本 App 的关系资源 pin。用户文稿、学习记录和蓝牙配对均不作为编译或安装输入。

[反馈本文](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Alpha%203.1%20external%20build%20inputs%20%2F%20%E6%9E%84%E5%BB%BA%E8%BE%93%E5%85%A5&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FEXTERNAL_BUILD_INPUTS.md%0A%0A) · [Give feedback on this page](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Alpha%203.1%20external%20build%20inputs%20%2F%20%E6%9E%84%E5%BB%BA%E8%BE%93%E5%85%A5&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FEXTERNAL_BUILD_INPUTS.md%0A%0A)
