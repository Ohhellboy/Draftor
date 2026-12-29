# Draftor Alpha 3.1 · Waveshare ST7305 · 2026-12-27

> **[写给开发者的话](DEVELOPER_NOTE.zh-CN.md)**　我在开始这个项目之前没有软件开发经验。如果这份文档有写得不清楚的地方，[欢迎告诉我](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Waveshare%20ST7305%20%C2%B7%202026-12-27&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FALPHA3_1_VALIDATION.md%0A%0A)。
>
> **[A note to developers](DEVELOPER_NOTE.md)**　I had no software development experience when I started this project. [Let me know if anything is unclear](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Waveshare%20ST7305%20%C2%B7%202026-12-27&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FALPHA3_1_VALIDATION.md%0A%0A).

[目标清单 / Target](../release/alpha3.1/WAVESHARE_RLCD42.json) · [构建比对 / Build identity](../release/alpha3.1/BUILD_IDENTITY.json) · [Alpha 3](ALPHA3_VALIDATION.md)

微雪非触控版，旋转 180°，16 MiB Flash、8 MiB OPI PSRAM，开启电量提示。只写入活动 App，独立读回一致，写入扇区以外的内容保持不变。一次真机写作验收覆盖同一键盘回连、电量图标、横排引号、快速选词后输入标点、横竖翻组、滚屏、重启恢复自动稿、F7 手动稿和 F8 保护稿。原卡已有 3.1 状态，旧稿正文和已有学习键保留，新增一个学习键。

两条漏标点路径在主机复现并复测通过。原 27 项主机测试中 24 项通过，绘制坐标、连续导航和候选数上限三项旧断言仍失败。旧库首次导入有软件验证依据。本次未在真机验证首次导入、新增用户词、网页安装或空板首装，也未做多键盘兼容、断电或续航标定专项。

The active App alone was written and independently read back. Bytes outside the written sectors were unchanged. One writing session covered keyboard reconnection, the battery icon, quotation marks, rapid selection followed by punctuation, paging in both orientations, scrolling, autosave after restart, F7 and F8. Existing documents and learning keys survived. The card already held 3.1 data.

Both punctuation regressions passed host rechecks. Of 27 historical checks, 24 passed. Rendering coordinates, continuous navigation and the candidate limit still failed existing assertions. First import has software evidence only. The device session did not exercise first import, adding a user word, browser installation or blank-board setup. It does not establish keyboard coverage, power-loss tolerance or battery runtime.

[反馈本文](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Waveshare%20ST7305%20%C2%B7%202026-12-27&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FALPHA3_1_VALIDATION.md%0A%0A) · [Give feedback on this page](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Waveshare%20ST7305%20%C2%B7%202026-12-27&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FALPHA3_1_VALIDATION.md%0A%0A)
