# Draftor Alpha 3.1 · Known issues / 已知限制

[安装与升级](INSTALL.zh-CN.md) · [Installation](INSTALL.md) · [验收范围 / Validation](ALPHA3_1_VALIDATION.md) · [容量与使用限制](LIMITS.zh-CN.md) · [Capacity and usage limits](LIMITS.md)

## 简体中文

### 已经自动保存了，为什么按 F7 看到的是更早的内容？

`F7` 读取手动稿。自动保存会更新当前文稿，手动稿可以保留更早的内容。只想核对版本时，在确认页按 `Esc` 退出。有保护稿时，按 `F8` 核对提示，确认后找回。

### 显示「手动稿待确认」怎么办？

想查看待确认的手动稿，先按 `F7`。想保留眼前这份稿，按 `F6`。如果出现「替换待确认的手动稿？」或「替换原 F8 保护稿？」，先核对将要被替换的内容。拿不准时按 `Esc` 取消。

### 「文稿已存，学习保存失败」时能关机吗？

这条提示只确认正文已经保存。请保留当前文稿，按提示处理故障，回到正文按 `F6` 重试。等底栏显示「已保存」再关机。仍然失败时，请记下提示，保留原卡和备份，避免格式化或覆盖文件。

### 看到「学习未继承，原记录保留」怎么办？

旧记录仍在卡上。保留原卡和独立备份。不要手动合并学习目录或用旧记录覆盖新版。反馈时提供升级前后版本和提示即可，无需上传个人词库。

### 从 Alpha 3 升级，常选的词还会排在前面吗？

原卡上尚无新版个人数据时，第一次启动 Alpha 3.1，草稿机会自动继承兼容的学习记录。常选的词仍有机会排在前面，具体排第几还要看同一编码下有哪些候选。卡上已有有效的新版记录时，就沿用新版。[如何备份原卡](INSTALL.zh-CN.md#backup)

### 暂停选词学习，会把以前的记录清掉吗？

不会。暂停期间，草稿机暂时不用以前的选词习惯排序，也不记下新的选择。「我的词库」里的词仍然能用。恢复后，原来的偏好会重新生效，暂停期间的选择不补记。正常开机后，选词学习默认开启。

### 为什么键盘还是连不上？

先确认键盘支持低功耗蓝牙（BLE）。有多种连接模式的键盘，请选 BLE。断开它与其他设备的连接，再进入配对模式。如果草稿机已经连着另一把键盘，请先断开那一把。

有些 BLE 键盘仍可能配对失败。反馈时请附上键盘型号、连接模式和屏幕下方的提示。

### 没装电池，为什么也会显示格数？

只接 Type-C 电源时，草稿机也可能在电池端读到电压，因此会显示格数。估算剩余电量时，请参考单独用电池供电时的读数。

[更新说明](RELEASE_NOTES.zh-CN.md) · [安装与升级](INSTALL.zh-CN.md) · [操作手册](USAGE.zh-CN.md) · [快捷键速查](KEYBOARD.zh-CN.md)

## English

### Why does F7 show older text after autosave?

`F7` retrieves a manual save. Autosave updates the current manuscript and can leave an earlier manual version in place. To inspect only, press `Esc` at the confirmation screen. If there is a protected copy, press `F8` and check the prompt before retrieving it.

### What does 手动稿待确认 (Manual save pending confirmation) mean?

Press `F7` to check the pending manual version first. To keep the current text, press `F6`. If prompted to replace a pending manual version or the existing F8 copy, check which text would be replaced. Press `Esc` to cancel if unsure.

### Can I switch off after 文稿已存，学习保存失败?

This message confirms only that the manuscript was saved. Keep the manuscript open, follow the prompt, address the problem and press `F6` in the editor to retry. Wait for 已保存 (Saved) before switching off. If the issue persists, record the message, preserve the card and backup, and avoid formatting or overwriting files.

### What if I see 学习未继承，原记录保留?

The original history is still on the card. Keep the card and a separate backup. Avoid merging history folders or overwriting new records with old ones. Report the versions and prompt. Keep personal dictionaries private.

### Will Draftor remember my choices after I upgrade from Alpha 3?

On first use of an Alpha 3 card with no Alpha 3.1 personal data, Draftor automatically imports compatible learning history. Your usual words can still rank higher, depending on the other candidates. Valid Alpha 3.1 history takes priority. [Back up your card](INSTALL.md#backup)

### Does pausing learning erase my history?

No. Draftor sets your preferences aside and stops recording choices. You can still use your dictionary. Resuming restores your preferences and skips choices made during the pause. Learning is on by default at startup.

### Why won’t my keyboard connect?

Select Bluetooth Low Energy (BLE) mode. Disconnect the keyboard from other devices and Draftor from any other keyboard. Start pairing again.

Some BLE keyboards may still fail to pair. Report the model, mode and bottom-bar message.

### Why do I see bars with the battery removed?

USB-C power alone can produce a voltage at the battery terminals. Draftor may show bars as a result. To estimate the remaining charge, check the indicator while running on battery power alone.

[Release notes](RELEASE_NOTES.md) · [Installation](INSTALL.md) · [User guide](USAGE.md) · [Keyboard reference](KEYBOARD.md)

## Historical Alpha 2.2 observations / 历史记录


Alpha 2.2 adds the Waveshare target while retaining Chinese Find and interface labels. Keep independent exports of important manuscripts. The limits below apply to the current product; historical measurements retain their original version names.

Alpha 2.2 增加微雪目标并保留中文查找及界面。使用时仍请独立导出重要文稿。以下说明当前限制；历史测量保留原版本归属。

## Waveshare Alpha 2.2 / 历史微雪范围

The accepted R5 F-01 input-stall finding is closed only for the tested Waveshare board, Logitech keyboard and Fn configuration. No new keyboard-internal or air-interface evidence is claimed. HOGP all-Input subscriptions and CCCD readback stay enabled independently of diagnostics. Menu footer overlap is fixed; no quantified trash performance claim is made.

R5 had one reboot “存储异常” observation without a captured status/stage. Host reproduction proves a narrower issue: a valid imported body/CURRENT with no optional position record returned `OK_DEGRADED / position_fallback`. Alpha 2.2 uses the snapshot's valid default cursor and returns `OK / position_default` only for `NOT_FOUND`. Corruption, mismatch, I/O, genuine body/metadata recovery and PARTIAL still warn. This is not proof of the historical event's exact cause. See [Alpha 2.2 hardware qualification](ALPHA2_2_VALIDATION.md) for the final unedited import/reboot/export outcome.

历史警告的实际分支未知；本轮不把“提示消失”当作数据安全证明。正常位置缺省与真实损坏分开处理；真实警告仍须留证。原机也编译验证这项共享修改，但没有新原机实测或可刷发行资产。

Waveshare qualification is USB-powered, on the same tested keyboard and Linux/Pi USB host. Battery/PWR shutdown semantics, long stress, other cards/keyboards/hosts, new-board fresh installation and Wi-Fi/QR exchange remain limited or untested. Wi-Fi/QR stays available as an inherited experiment; original-board evidence is not relabelled as Waveshare evidence. No automatic TF repair or namespace adoption is provided.

## Large libraries / 大文库

The catalog keeps up to 128 complete metadata entries in RAM. Normal manuscripts and trash both contribute to that catalog size. Beyond the cache boundary, opening the list, paging, restoring or renaming can require repeated scans and become noticeably slow. 128 is a cache boundary, not a manuscript limit; large-library performance remains open.

目录在 RAM 中缓存最多128项完整元数据，正常文稿和回收站共同参与这个规模。超过缓存容量后，打开列表、分页、恢复或改名可能反复扫描目录，因此会明显变慢。128是缓存边界，不是文稿硬上限；大文库性能仍待改进。

Export finished writing regularly. Moving it to the trash does not reduce the combined count. There is currently no public bulk-archive or permanent-delete workflow; do not delete internal records or edit META/CURRENT by hand to make the library smaller.

建议定期导出已完成的文稿。移入回收站不能减少总数；当前也没有面向用户的批量归档或永久删除流程。不要为了缩小文库而手工删除内部记录、修改 META 或 CURRENT。

## Current limits / 当前限制

- **2 MiB slots cannot accept this App.** Alpha 1 users should back up manuscripts and necessary data, erase internal flash, and follow the original-board [fresh-install procedure](INSTALL_ALPHA2_1.md). The TF card does not need formatting. / 旧2 MiB槽装不下本版；Alpha 1 用户请先备份，清除内部 Flash 后全新安装，不格式化 TF 卡。
- Resources must be the exact format4 set; format2 files/Ready markers do not make a mixed directory compatible. / 不混用旧新资源或伪造 Ready。
- Some activation/warm-query costs and synchronous full-screen blocking remain; see [Performance](PERFORMANCE.md). / 激活、热查询子段及同步整屏仍有代价。
- Abbreviated/mixed Pinyin, selectable fonts and complete Pico writing firmware remain unavailable. Chinese Find and the current Chinese menus are described in the user guide. / 简拼混拼、字体切换和 Pico 整机固件仍未提供；中文查找及现有中文菜单见使用手册。
- Experimental F10 local Wi-Fi transfer and QR pages exist in the fixed image; Wi-Fi starts off, Esc returns to writing without turning it off, and F10 then O turns it off. The performance and FW1 evidence covers Wi-Fi off. / F10实验热点/二维码已在固件；Esc不关热点，F10后O关闭，本轮性能证据覆盖关闭状态。

## Serial diagnostics / 串口诊断

> **[写给开发者的话](DEVELOPER_NOTE.zh-CN.md)**　我在开始这个项目之前没有软件开发经验。如果这份文档有写得不清楚的地方，[欢迎告诉我](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Known%20issues%20%2F%20%E5%B7%B2%E7%9F%A5%E9%99%90%E5%88%B6&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FKNOWN_ISSUES.md%0A%0A)。
>
> **[A note to developers](DEVELOPER_NOTE.md)**　I had no software development experience when I started this project. [Let me know if anything is unclear](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Known%20issues%20%2F%20%E5%B7%B2%E7%9F%A5%E9%99%90%E5%88%B6&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FKNOWN_ISSUES.md%0A%0A).

The author requested removing serial composition-code and input-timing observation from the release. Its build sets `DRAFTOR_AUTH_OBSERVE=0`, telemetry profile 0 and capture 1: `ui_trace.cpp::traceUi` returns before recording input events, `service_endpoints.cpp` is excluded by its existing guard, and `device_main.cpp::idleDiagnostics` returns without draining an input stream. The ordinary diagnostic command parser is also disabled in this configuration. The target check rejects linked observer symbols and SW/input-text format strings.

作者已决定发行版关闭组成码与输入计时观察。沿用现有编译开关关闭采集/排出路径，并检查实际链接镜像中没有对应观察符号和格式字符串；没有重写输入法业务。

Startup/build identity, connection, memory/health and error diagnostics remain on the serial port; it is not a silent port. No persistent input-log writer is introduced. Review diagnostic output before sharing it. The earlier measured baseline did emit composition codes automatically and remains privately retained as comparison evidence; its image is not substituted for this release App.

串口仍保留启动标识、连接、内存/运行状态及错误诊断，不是完全静默；没有新增持久输入日志。分享诊断前仍应检查内容。此前实测基线确实默认输出组成码，作为原证据单独保留，不拿它替代这份发行App。

## Historical observations still open / 历史未彻底解释的现象

An intermittent first `n` in a longer Pinyin input was reported in earlier sessions; the latest finite session does not establish a general fix. Earlier display splitting/distortion under a different, unadopted coordination candidate is not a confirmed current format4/synchronous-delta fault. Both remain historical observations, not claims that every current input fails. Retained candidate/session assertion failures and missing hot-path observations are listed in the technical performance notes; packaging did not weaken those tests.

此前曾报告较长拼音中首次 `n` 未及时出现，后续有限会话不能作为普遍修复结论。旧未采纳协同候选上的分半/扭曲也不等于当前版已复现故障。旧断言失败及热路径缺项继续列账，本轮未放宽断言。

## Not fully qualified / 尚未充分覆盖

Long continuous use, unexpected power interruption during every storage phase, extreme memory pressure, different cards/keyboards/power arrangements, fresh-board installation and arbitrary cross-version downgrade remain incompletely qualified. The battery indication estimates voltage levels only. Existing USB save/export/reopen evidence and earlier Wi-Fi/QR software and device evidence are retained; the latest performance and free-writing sessions kept Wi-Fi off. See the [inherited Wi-Fi evidence and remaining gaps](WIFI_STATUS.md).

长期连续使用、存储各阶段断电、极限内存、不同卡/键盘/供电、新空板及任意降级尚未全面覆盖。电量格数按电压估算。USB保存导出重开及此前 Wi-Fi/二维码的软件、实机证据继续沿用；后续性能和自由写作会话保持 Wi-Fi 关闭。具体范围见[既有 Wi-Fi 证据与缺项](WIFI_STATUS.md)。

Report a short reproducible example, version and hardware details via [Issues](https://github.com/Ohhellboy/Draftor/issues). You do not need to upload a manuscript, full serial log or flash backup. Third-party provenance questions remain in [Resource Status](RESOURCE_STATUS.md).

反馈时提供简短复现、版本及硬件信息即可，不需上传私人稿、整段串口或 Flash备份。[资源来源未决事项](RESOURCE_STATUS.md)另列。

[反馈本文](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Known%20issues%20%2F%20%E5%B7%B2%E7%9F%A5%E9%99%90%E5%88%B6&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FKNOWN_ISSUES.md%0A%0A) · [Give feedback on this page](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Draftor%20Alpha%203.1%20%C2%B7%20Known%20issues%20%2F%20%E5%B7%B2%E7%9F%A5%E9%99%90%E5%88%B6&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FKNOWN_ISSUES.md%0A%0A)
