# Draftor Alpha 版本约定 / Alpha versioning

> **[写给开发者的话](docs/DEVELOPER_NOTE.zh-CN.md)**　我在开始这个项目之前没有软件开发经验。如果这份文档有写得不清楚的地方，[欢迎告诉我](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Draftor%20Alpha%20%E7%89%88%E6%9C%AC%E7%BA%A6%E5%AE%9A%20%2F%20Alpha%20versioning&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2FVERSIONING.md%0A%0A)。
>
> **[A note to developers](docs/DEVELOPER_NOTE.md)**　I had no software development experience when I started this project. [Let me know if anything is unclear](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Draftor%20Alpha%20%E7%89%88%E6%9C%AC%E7%BA%A6%E5%AE%9A%20%2F%20Alpha%20versioning&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2FVERSIONING.md%0A%0A).

Draftor 使用 **Alpha X.Y** 表示产品测试版；bgIME 的版本号独立维护。

| 变更 | 产品名称 |
| --- | --- |
| 实际集成作者接受的 bgIME 新实现或新版本 | X 增加，Y 从 0 开始；可以简称 Alpha X |
| bgIME 不变，编辑器、Find、界面、字体、传输、设备适配或构建发生变化 | X 不变，Y 增加 |
| 只修正文档，不形成产品发行 | 不强制增加版本号 |

判断 bgIME 是否更新，要核对 Core、Extension、Wubi 的实际实现、API 和配套资源绑定。构建日期、目录改名或产品包装变化不能代替这项判断。即使 API 未改，实现也可能有变化；遇到未解释的引擎差异，应先查清并由作者确认。词库或索引单独更新是否属于引擎换代，也由作者对该次更新作出决定。

历史微雪发行包括 **Alpha 2.2**，tag 为 **`v0.1.0-alpha.2.2`**。微雪板适配、HOGP/底栏修正及正常位置缺省恢复属于产品修订；bgIME Core/Extension/Wubi、format4 与资源 pins 未改。Core `0.13.1-rc.1`、API `0.13.0`、Core CMake `0.13.1`、Extension `0.8.4-rc.1` / CMake `0.8.4` 继续保留；Wubi 以本次源码和原资源 pin 绑定，不另造版本号。

此前的 **Draftor Alpha 3**，首批提供微雪旋转 180° 固件，tag 为 `v0.1.0-alpha.3`。本版集成选词学习和新的位置索引。Core、Extension 的对外版本号及公开 API 编号保持各模块原值。

本次微雪版为 **Draftor Alpha 3.1**，沿用作者确认的产品编号。Core 和 Extension 已加入用户词库等修改，沿用原模块及 API 编号。请按发行标签核对实现。

## English

Draftor uses **Alpha X.Y** for product prereleases. Increase X only when the release actually integrates an author-accepted bgIME implementation or version update; reset Y to zero and optionally display the name as Alpha X. When bgIME is unchanged, other product changes increment Y. Documentation-only edits do not require a product release.

Compare the actual Core, Extension and Wubi implementation, API and resource bindings when making that decision. An unchanged API alone does not prove an unchanged engine. Dates, directory names and packaging do not constitute engine updates. The author decides how an independent dictionary or index update affects the series.

An earlier Waveshare release was Alpha 2.2. bgIME maintains its own versions, listed above. Its existing implementation and resource bindings remain in use.

Waveshare Alpha 3.1 updates Core and Extension for the user dictionary. Use the product tag for the exact code. Module and API version numbers remain unchanged.

Draftor Alpha 3 integrates selection learning and the relation index. The first firmware target is Waveshare, rotation 180°. bgIME keeps its independent module and API versions.

## 名称与 tag / Names and tags

| 名称 / Name | Tag |
| --- | --- |
| Alpha 2 | `v0.1.0-alpha.2` |
| Alpha 2.1 | `v0.1.0-alpha.2.1` |
| Alpha 2.2 | `v0.1.0-alpha.2.2` |
| Alpha 3（实际集成 bgIME 更新时 / after a bgIME update） | `v0.1.0-alpha.3` |
| Alpha 3.1 | `v0.1.0-alpha.3.1` |

这是本项目对 Alpha 序列的约定，不重新定义 SemVer 的 MAJOR.MINOR.PATCH。`0.1.0` 保持不变，旧 tag 不改成 `alpha.2.0`；各段按整数理解，2.10 不是小数 2.1。

These are project-specific meanings for the Alpha sequence, not a redefinition of SemVer MAJOR.MINOR.PATCH. Keep `0.1.0` and the existing `alpha.2` tag. Treat each dot-separated component as an integer, so 2.10 is not the decimal 2.1.

[反馈本文](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Draftor%20Alpha%20%E7%89%88%E6%9C%AC%E7%BA%A6%E5%AE%9A%20%2F%20Alpha%20versioning&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2FVERSIONING.md%0A%0A) · [Give feedback on this page](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Draftor%20Alpha%20%E7%89%88%E6%9C%AC%E7%BA%A6%E5%AE%9A%20%2F%20Alpha%20versioning&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2FVERSIONING.md%0A%0A)
