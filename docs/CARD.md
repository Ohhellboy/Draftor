# Move your manuscripts to a new card

[简体中文](CARD.zh-CN.md) | **English**

For Alpha 3 and 3.1 on Waveshare. **Keep the current firmware.** Use a blank microSD card. If both cards contain manuscripts, back them up separately and avoid merging or overwriting their contents.

### 1. Save in your current version and switch off

- **Alpha 3.** Finish typing, end transfers and return to the editor. If learning is on, press `Ctrl+F6` once. Some keyboards also require `Fn`. Switch off when you see `Saved; safe power off`. If you edited the text after pausing learning, press `F6` and wait for the save to finish before switching off.
- **Alpha 3.1.** Finish typing, end transfers and return to the editor. Press `F6`, `Ctrl+S` or `Cmd+S`. Switch off when the bottom bar shows 已保存 (Saved).

### 2. Copy the original card to your computer

With power off, remove the card. Copy everything, including hidden files and folders, to a new folder on your computer. Check the backup and safely eject the card. Exporting TXT alone leaves out learning history.

### 3. Copy the backup contents to the new card

Copy **everything inside the backup folder**, including hidden items, to the root of the new card. Keep the names unchanged. You should see `HANIME` as soon as you open the card. If you see only the backup folder, the files are one level too deep.

### 4. Start Draftor with the new card

Eject the new card safely. With Draftor off, insert it. Start Draftor, press `F2` and open a familiar manuscript. Keep the original card and backup until you have checked the text.

<a id="folders"></a>

### Checking your backup

Copy every folder, including names containing `TEST`. An Alpha 3 card may lack the new folders. There is no need to create them by hand.

| Folder at the root of the card | Contents |
|---|---|
| `WAVESHARE_R7_L1_AREV1_DOC_TEST_20261112` | Manuscripts and hidden markers |
| `WAVESHARE_R7_L1_AREV1_TEST_20261112` | Alpha 3 learning history |
| `BGIME_L2_R1_STATE` | Alpha 3.1 history and user dictionary |
| `BGIME_L2_R1_WORDS` | Computer-prepared word pack, if present |
| `HANIME` | System dictionary and fonts |
| `WAVESHARE_R7_L1_AREV1_RES_20261112` | Learning index |

[Upgrade from Alpha 3](INSTALL.md#upgrade) · [User guide](USAGE.md) · [Keyboard reference](KEYBOARD.md)
