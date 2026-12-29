# Draftor Alpha 3.1 user guide

[简体中文](USAGE.zh-CN.md) · **English**

For the non-touch Waveshare ESP32-S3-RLCD-4.2. [Installation and upgrades](INSTALL.md) · [Keyboard reference](KEYBOARD.md) · [Look up a key by screen](KEYBOARD.md#by-key) · [Capacity and usage limits](LIMITS.md)

## 1. Common keys

Hold the keys together for `Ctrl+J`. For `F9` → `E`, press `F9` first, then `E`. If the top row normally controls volume or brightness, hold `Fn` to send the function key.

| Task | Keys | Result or condition |
|---|---|---|
| Switch languages | `Caps Lock` | Finish or cancel composition first |
| Switch Chinese schemes | `Ctrl+Space` or `Cmd+Space` | Check 双, 全 or 五 in the bottom bar |
| Select text | `Shift+Arrow` | Extend or reduce the selection in the editor |
| Add a word | `Ctrl+J` | 2–8 consecutive Chinese characters in either Pinyin scheme |
| Manage words | `Ctrl+Shift+J` | Open 我的词库 (My dictionary) |
| Find text | `Ctrl+F` or `Cmd+F` | Open or close Find |
| Open the manuscript list | `F2` | Select a title, then press `R` to rename or `F1` for help |
| Switch layout | `F4` | Horizontal or vertical writing |
| Save manually | `F6`, `Ctrl+S` or `Cmd+S` | Save in the editor and keep the learning setting |
| Review a manual save | `F7` | Check the version before confirming |
| Recover a protected copy | `F8` | When a protected copy exists |
| Pause or resume learning | `Ctrl+F6` | Only changes selection learning |
| Transfer manuscripts | `F9` or `F10` | USB menu or local Wi-Fi page, respectively |

## 2. Chinese input and the user dictionary

[Pinyin length and candidates](LIMITS.md#chinese-input) · [Dictionary capacity messages](LIMITS.md#personal-dictionary-and-learning)

### Choose an input mode

In both layouts the title appears at the top and the estimated battery level at the top right. The bottom bar shows `En` for direct English input, 双 for Xiaohe Shuangpin, 全 for Full Pinyin or 五 for Wubi 86.

Type a code and press the number beside the candidate, or press Space for the highlighted choice. In horizontal text, comma and full stop move to the previous and next groups. In vertical text, they move to the next and previous columns. You can type a comma or full stop immediately after selecting the complete word. Press `Esc` to step out of candidate selection and composition.

### Add 鹿邮 to your dictionary

Choose Full Pinyin or Xiaohe Shuangpin in the manuscript editor. Either layout works. Use 2–8 consecutive Chinese characters without spaces or punctuation. Choose one way to open 收入本机 (Add to device).

- **As you type.** Enter 鹿 followed by 邮. Once both appear in the manuscript, press `Ctrl+J` without moving the cursor. Draftor starts with the last two characters. For a longer word press its length, such as `4` for four characters.
- **From a selection.** Use `Shift+Arrow` to select 鹿邮 in existing text, then press `Ctrl+J`. The selection determines the length.

1. **Check the reading.** Use Full Pinyin without tones for every character, here `lu` and `you`. Use the arrows to pick a character, or Space or `Tab` to move to the next one.
2. **Confirm.** Once the correct word and reading appear, press `Enter` once. 已收入本机 confirms a new entry. Press `Esc` before confirming to cancel.
3. **Use the word.** If the original text is still selected, press `Esc` to clear the selection before typing. Move to the insertion point. Type `luyou` in Full Pinyin or `luyz` in Xiaohe Shuangpin. Press the number beside 鹿邮.

### Find a word or edit a reading

In either Pinyin scheme, finish composition and press `Ctrl+Shift+J` to open 我的词库 (My dictionary). Use Up and Down to select a word, Left and Right to change pages, and `Enter` for details. Press `Ctrl+F` and type a Full Pinyin or Xiaohe code. `Enter` finds the next match. `Esc` returns to the list.

Select a word added on this device and press `R`. Check each syllable in Full Pinyin and press `Enter`. 读音已修改 confirms the change. Press `Esc` to cancel.

### Reset learning or remove a word

In the editor, turn learning on and type in Full Pinyin or Xiaohe Shuangpin. Suppose 鹿邮 is candidate `1`.

| Where | Key | Result |
|---|---|---|
| Editor candidates | `Ctrl+1` | Clears the learning history for 鹿邮. The word stays available. |
| Editor candidates | `Alt+1` | Opens the removal prompt for a user or system word of 2–8 consecutive Chinese characters. |
| My dictionary | `D` | Select a user entry, then press `D` to open the same prompt. |

Use the number beside the word with `Ctrl` or `Alt`. Check the word, reading and source before removal. Press `Enter` to confirm or `Esc` to cancel.

Removal hides all readings of the word from the editor’s Pinyin candidates and clears its shared learning history. Existing text and system dictionary files stay intact.

## 3. Saving, shutdown and recovery

[Manual saves and protected copies](LIMITS.md#manuscripts-and-saves)

### When can I switch off?

Finish composition and end transfers. Return to the editor. **Once the bottom bar fully displays 已保存 (Saved), you can switch off.** This also applies after autosave. Leave the power on while you see 未保存 (Unsaved), 等待保存 (Waiting to save) or 保存中… (Saving).

### When should I press F6?

Use `F6`, `Ctrl+S` or `Cmd+S` to keep a copy of the text and cursor position, even just after autosave. Later autosaves update the manuscript and keep this manual version.

Draftor also handles pending writes for learning history and the user dictionary. If you see 文稿已存，学习保存失败 (Learning save failed) or 正文已存，位置待存，按 F6 (Position pending), keep the text open. Follow the prompt, resolve the issue and press `F6` to retry. Check any replacement prompt first.

### Pause or resume learning

Press `Ctrl+F6` in the editor for 学习已暂停 (Learning paused). Press again for 学习已开启 (Learning on). The shortcut does not request a manual save. Saving leaves the learning setting unchanged. Some keyboards require `Fn+Ctrl+F6`.

During a pause, Draftor sets aside previous preferences and stops recording new choices. Your dictionary remains available. Resuming restores the preferences and skips choices made during the pause.

### Review a manual save or retrieve a protected copy

1. In the current manuscript press `F7`. Check the number and opening text. If an earlier manual save exists, press `Tab` to switch. Press `Esc` to cancel or `Enter` to load the selected version.
2. Check the text and cursor. Press `F6` to keep the restored version. If you only want to compare, leave the text untouched and wait before saving.
3. If a protected copy exists, press `F8`. Check the prompt, then press `Enter` to retrieve it or `Esc` to cancel. After retrieval press `F6` and wait for 已保存 (Saved).

**Check the prompt.** 保留原 F8 保护稿 means `F8` will retrieve the existing protected copy. 将替换原 F8 保护稿 means continuing will replace that copy. If you still need it, press `Esc` and retrieve it with `F8` first.

If prompted to save first, press `F6`, wait for the save to finish, then press `F8` again.

### Leaving a restored manual version

If Draftor asks whether to keep the restored text, use Up and Down and press `Enter` to confirm.

| Option | Result |
|---|---|
| 保留为当前版本 (Keep as current) | Save the restored text and continue the original action |
| 放弃这次恢复 (Discard recovery) | Reopen the most recent saved text. This cannot retrieve unsaved changes |
| 返回编辑 (Return to editing) | Stay here and decide later. `Esc` also takes you back |

### If you see 版本冲突 (Version conflict)

In the read-only preview, press `Tab` to compare the manual and automatic versions. Press `Esc` for the full text or `F2` to leave for now. Display the version you want to keep and press `F6`. Once saved, you can retrieve the other version with `F8`. Read any replacement prompt carefully.

## 4. Keyboard, layout and manuscripts

[Clipboard and undo](LIMITS.md#editing-and-undo) · [Library size and Trash](LIMITS.md#manuscripts-and-saves)

### Reading the battery indicator

**The bars at the top right are an estimate based on battery voltage. Actual charge may differ, so use them as a guide.** Four bars may appear before the battery is full. A bar does not always represent 25% of the charge.

The first reading gives one bar below 3.60 V. At 3.60 V, 3.80 V and 3.95 V, it moves to two, three and four bars respectively. Draftor usually checks every five minutes. Small fluctuations near a threshold leave the icon unchanged. A question mark means no reading is available yet.

### Switch writing layouts

Press `F4`. The arrow keys follow the layout on screen when moving or selecting text. `Home` and `End` use logical lines delimited by explicit line breaks. Soft wrapping does not start a new logical line.

### Pair or reconnect a keyboard

Put your BLE keyboard in pairing mode, usually by holding a channel key. If a six-digit code appears, type it and press `Enter`. Follow any confirmation prompt on Draftor.

Choose the original channel to reconnect. Disconnect the current keyboard before switching. Draftor remembers up to three keyboards. A fourth replaces the oldest record only after successful pairing.

### Manuscript list, Trash and Rename

Press `F2` to open the list. Use Up and Down to select, Left and Right for pages, and `Enter` to open. Press `N` to create a manuscript. `D` or `Delete` asks for confirmation before moving a manuscript to Trash. Press `T` for Trash. Select an item and press `Enter` to return it to the list. It stays closed.

Select a title and press `R` to rename it. Letters now enter the name. For Chinese, select each candidate into the name field, then press `Enter` to confirm the entire name. `Esc` cancels the whole change and keeps the original name.

In the list or Trash, press `F1` for help on the current screen. Use Left and Right for pages and `Esc` to close. See the [keyboard reference](KEYBOARD.md#files) for details.

### Find text

Finish composition and press `Ctrl+F` or `Cmd+F`. Type Chinese or English. Chinese candidates go into the query field only. After composition, `Enter` finds the next match and `Shift+Enter` the previous one. Search wraps at either end. `Ctrl+I` toggles English case sensitivity.

Move with Left and Right in horizontal text, Up and Down in vertical text. Hold `Shift` to select. `Ctrl+A` or `Cmd+A` selects the query. Typing replaces a selection. `Backspace` or `Delete` removes it.

Press `Esc` to cancel an unfinished composition. Press again to close Find. Find locates text without replacing it.

## 5. Importing and exporting manuscripts over USB

[TXT size and Inbox capacity](LIMITS.md#transfers-and-keyboards)

The import inbox holds 512 KiB. Turn off Draftor’s Wi-Fi hotspot before using USB.

Connect Draftor’s USB data port to a computer to exchange TXT manuscripts, much as you would copy files to or from a USB drive. No network connection is needed.

| Mode | What appears on the computer | Purpose |
|---|---|---|
| Export | A read-only drive containing the current manuscript as `DOCUMENT.TXT` | Copy text from Draftor to the computer. |
| Import (Inbox) | A temporary writable drive | Receive TXT files from the computer, then import them on Draftor as new manuscripts. |

**For both import and export, safely eject the drive on the computer before leaving Draftor’s USB screen.**

### Exporting to a computer

1. Connect Draftor to the computer with a USB data cable.
2. On Draftor, press `F9`, then `E`.
3. Wait for the new USB drive to appear on the computer, then open it.
4. Copy `DOCUMENT.TXT` to the computer.
5. Safely eject the drive on the computer.
6. Return to Draftor and follow the on-screen instructions to exit. If the USB screen is still open, press `Esc` to go back.

The read-only drive exposes a text copy of the current manuscript. Other files on the card stay private.

**The exported file does not stay in sync with Draftor.** Editing the copied TXT file on the computer does not change the original manuscript on Draftor.

### Importing from a computer

1. Connect Draftor to the computer with a USB data cable.
2. On Draftor, press `F9`, then `I`.
3. Wait for the Inbox drive to appear on the computer, then copy the `.txt` files you want to import onto it.
4. Once copying is complete, **safely eject the Inbox drive on the computer**.
5. Draftor checks the received files and lists the TXT files available to import. Use `↑` and `↓` to select a file, then press `Enter` to import it.
6. After a successful import, press `Enter` to open the new manuscript, or `Esc` to return to the original manuscript without switching to the new one.

If the result screen shows 创建结果待确认 (Creation pending confirmation) with an operation number, press `R` to check the result before trying another import.

**Importing creates a new manuscript and does not overwrite your original.** The manuscript you are editing changes only when you explicitly choose to open the new one.

Inbox is only a temporary receiving area. After copying files into it, you still need to complete the import on Draftor. Otherwise, files not yet imported may be lost when you leave the transfer mode or the device loses power. Do not unplug the cable or turn off the device while the computer is writing to Inbox.

Keep the original files for important manuscripts on your computer. Do not use the temporary inbox as your only backup.

## 6. Transferring manuscripts over local Wi-Fi

[Connected devices and timeouts](LIMITS.md#transfers-and-keyboards)

Local Wi-Fi transfer is experimental.

Draftor can create its own Wi-Fi hotspot so a phone browser can open the local transfer page to import or export manuscripts. You do not need the venue’s Wi-Fi network or a cloud account.

### Connecting a phone

Wi-Fi is off by default at startup. First finish or cancel any Chinese input and wait for saving to finish. If a USB transfer is active, leave it as described in the previous section.

1. Press `F10` to open the local hotspot page.
2. On the connection QR-code page, scan the code with your phone to join Draftor’s hotspot.
3. Press `Tab` to switch to the URL QR-code page, then use your phone to open the local transfer page.
4. Import or export manuscripts in the phone browser.

If scanning the QR codes is inconvenient, press `P` to view the manual connection information, then connect using the hotspot details and address shown on screen.

Manuscripts imported over Wi-Fi are also saved as new manuscripts. They do not directly overwrite or switch the manuscript currently being edited.

### Returning to writing and turning off the hotspot

Press `Esc` to return to writing, **but the hotspot stays on**.

When you have finished transferring and want to turn off the hotspot, press `F10` to return to the Wi-Fi page, then press `O`.

USB and Wi-Fi manuscript transfer cannot be used at the same time. Turn off the Wi-Fi hotspot before switching to USB.

## 7. If something goes wrong

If you see a save error, an unexpected restart, a memory error or a stop message such as `HALT`, stop typing or repeating the current operation.

Note the message on screen and what you were doing before the error. Take a photo if convenient. When the cause is unclear, avoid repeatedly forcing a restart, especially during saving or transfer. Do not format the TF card, delete manuscript directories or overwrite existing resources to troubleshoot the problem.

To report a problem, use [GitHub Issues](https://github.com/Ohhellboy/Draftor/issues) and describe your board model, firmware version, the steps you took and what happened. **You do not need to upload private manuscripts, complete input logs or Flash backups.** Before sharing screenshots or diagnostic information, check whether they contain private text or device information.

Alpha 3.1 is still a test release. Regularly export important manuscripts and keep a separate backup. See [Known Issues](KNOWN_ISSUES.md) for other limitations and privacy information.

---

[Project home](../README.en.md) · [Release notes](RELEASE_NOTES.md) · [Installation](INSTALL.md) · [Hardware wiring](HARDWARE.md)
