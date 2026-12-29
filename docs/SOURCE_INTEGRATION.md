# Source integration / 源码入口

> **[写给开发者的话](DEVELOPER_NOTE.zh-CN.md)**　我在开始这个项目之前没有软件开发经验。如果这份文档有写得不清楚的地方，[欢迎告诉我](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Source%20integration%20%2F%20%E6%BA%90%E7%A0%81%E5%85%A5%E5%8F%A3&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FSOURCE_INTEGRATION.md%0A%0A)。
>
> **[A note to developers](DEVELOPER_NOTE.md)**　I had no software development experience when I started this project. [Let me know if anything is unclear](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Source%20integration%20%2F%20%E6%BA%90%E7%A0%81%E5%85%A5%E5%8F%A3&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FSOURCE_INTEGRATION.md%0A%0A).

[Alpha 3.1 product](../integration/product/) · [User dictionary](../integration/product/src/l2_words.cpp) · [Core view](../integration/product/dependencies/core/include/hanime/user_lexicon.hpp) · [Build](BUILD.md)

## Alpha 2.1 history / 历史记录

Alpha 2.1 combines Chinese Find, Chinese menus and the revised editor status display with the existing Alpha 2 engine and runtime resources. Product versions follow [VERSIONING.md](../VERSIONING.md).

Alpha 2.1 在既有Alpha 2引擎与运行资源上加入中文查找、中文菜单和编辑器状态栏。产品版本约定见上述文档。

| Entry / 入口 | Source / 实现 |
| --- | --- |
| bgIME Core / Extension / Wubi | `integration/product/dependencies/core`, `extension`, `wubi` |
| Body / 编辑器正文 | `integration/product/dependencies/common`, `platform/writing_app.cpp` |
| Find / 查找 | `dependencies/common/find_session.cpp`, `platform/writing_readers.cpp`, `src/find_display.cpp` |
| Menus and long names / 菜单与长名 | `platform/docmanager_display.hpp`, `menu_name_layout.hpp`, `menu_name_preview.hpp` |
| Editor status / 编辑器状态 | `platform/editor_hud.hpp`, `editor_geometry.hpp`, `device_main.cpp` |
| Display / 显示 | `platform/ST7306_OsptekLpm8.cpp`, `display_delta.hpp` |
| Catalog cache / 目录缓存 | `dependencies/common/src/hanime_document/document_catalog.hpp`, original 128-entry full metadata cache |
| Active resource pins / 生效资源绑定 | `release/alpha2/pins/` |
| Build / 构建 | `tools/build_candidate.py`, `integration/product/scripts/build_s3.py` |

Paths in the table are relative to `integration/product/` unless they start with `integration/`, `release/` or `tools/`. The bgIME guide points to the canonical engine; it does not contain another engine copy.

表中路径以`integration/product/`为起点，标明`integration/`、`release/`或`tools/`的除外。bgIME说明页链接到同一份权威实现，不另存引擎副本。

[反馈本文](https://github.com/Ohhellboy/Draftor/issues/new?title=%E6%96%87%E6%A1%A3%E5%BB%BA%E8%AE%AE%20%C2%B7%20Source%20integration%20%2F%20%E6%BA%90%E7%A0%81%E5%85%A5%E5%8F%A3&body=%E6%96%87%E6%A1%A3%E9%A1%B5%E9%9D%A2%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FSOURCE_INTEGRATION.md%0A%0A) · [Give feedback on this page](https://github.com/Ohhellboy/Draftor/issues/new?title=Docs%20feedback%20%C2%B7%20Source%20integration%20%2F%20%E6%BA%90%E7%A0%81%E5%85%A5%E5%8F%A3&body=Documentation%20page%0Ahttps%3A%2F%2Fgithub.com%2FOhhellboy%2FDraftor%2Fblob%2Fmain%2Fdocs%2FSOURCE_INTEGRATION.md%0A%0A)
