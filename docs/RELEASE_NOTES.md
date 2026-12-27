# Draftor Alpha 3.1 for Waveshare

[简体中文](RELEASE_NOTES.zh-CN.md) · **English**

For the **Waveshare ESP32-S3-RLCD-4.2** (non-touch, ST7305, 16 MB). This update adds a user dictionary and a four-level battery indicator. It also improves connections with some Bluetooth Low Energy (BLE) keyboards.

### Upgrading from Alpha 3

**[Back up the entire card](INSTALL.md#backup) first.** Reinsert it after the upgrade to use your manuscripts and resources. Draftor imports compatible learning history on first startup if the card has no Alpha 3.1 personal data. Valid Alpha 3.1 history takes priority.

**After upgrading, `Ctrl+F6` only pauses or resumes selection learning.** Press `F6`, `Ctrl+S` or `Cmd+S` in the editor to save manually. Finish typing and end any transfers. Once the editor shows 已保存 (Saved) in the bottom bar, you can switch off. This also applies after autosave.

### New features

- **User dictionary.** In Full Pinyin or Xiaohe Shuangpin, press `Ctrl+J` to add 2–8 consecutive Chinese characters you just typed or selected in the manuscript. Both schemes can use the entry. Press `Ctrl+Shift+J` to find a word, edit its reading or remove it.
- **Battery indicator.** One to four bars at the top right show an estimate based on battery voltage. The actual charge may differ, so treat the bars as a guide.

### Improvements and fixes

- **Keyboards.** Draftor skips a check that could interrupt the connection when enabling media keys on some BLE keyboards. Pairing and reconnection steps are unchanged.
- **Recovery.** Press `F7` to review a manual save. Use `Tab` to switch if an earlier manual save exists. If there is a protected copy, press `F8` to retrieve it.
- **Chinese punctuation.** Adjusted spacing in horizontal text, including the space inside quotation marks. Fixed a problem that could drop a comma or full stop typed immediately after selecting a candidate.

### Downloads and guides

[Waveshare firmware](https://github.com/Ohhellboy/Draftor/releases/tag/v0.1.0-alpha.3.1) · [Installation](INSTALL.md) · [User guide](USAGE.md) · [Keyboard reference](KEYBOARD.md) · [Report an issue](https://github.com/Ohhellboy/Draftor/issues)
