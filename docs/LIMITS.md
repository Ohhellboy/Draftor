# Draftor Alpha 3.1 capacity and usage limits

[简体中文](LIMITS.zh-CN.md) · **English** | [User guide](USAGE.md) · [Keyboard reference](KEYBOARD.md) · [Developer notes](TECHNICAL_LIMITS.md)

For the non-touch Waveshare ESP32-S3-RLCD-4.2 (ST7305).

**Each manuscript** holds about 21,800 Chinese characters or up to 65,536 ASCII letters (64 KiB). **Each microSD card** holds up to 512 Draftor manuscripts, including those in Trash. For works longer than about 21,800 Chinese characters, consider writing and saving each chapter separately. Export important manuscripts regularly.

[Manuscripts and saves](#manuscripts-and-saves) · [Editing and undo](#editing-and-undo) · [Chinese input](#chinese-input) · [Personal dictionary and learning](#personal-dictionary-and-learning) · [Transfers and keyboards](#transfers-and-keyboards)

## Manuscripts and saves

Draftor measures text in UTF-8 bytes. The examples below assume 3 bytes per Chinese character and 1 byte per ASCII letter. Chinese punctuation typically takes 3 bytes, and some rare characters take 4. Spaces and line breaks count too. The actual byte count determines how much mixed text fits.

**Moving a manuscript to Trash or exporting it leaves the manuscript count unchanged.** At 512, you cannot create or import another manuscript even if the card has space. This release has no command to empty Trash. If you reach the limit, back up the entire card and [report the issue](https://github.com/Ohhellboy/Draftor/issues). Leave the manuscript directories intact.

| Task | Limit | What to expect |
|---|---|---|
| Write | 65,536 bytes, about 21,800 Chinese characters or 65,536 ASCII letters | In a new or reopened manuscript, typing or pasting text that would exceed the limit has no effect. You can still save the text already in the editor. |
| Browse the manuscript list | Up to 16 manuscripts per page in the list and in Trash | Press `F2` for the list, then `T` for Trash. With more than 128 manuscripts in total, opening the list, paging, renaming or restoring may take longer. |
| View manual saves for the current manuscript | Up to 2 manual saves | Press `F7`. If an earlier save exists, press `Tab` to switch between them. Autosave updates the current manuscript and leaves manual saves intact. |
| Retrieve the current manuscript’s protected copy | `F8` can retrieve up to 1 protected copy | When you restore an earlier draft, Draftor may protect the version you are leaving. If you see 将替换原 F8 保护稿 (Replace existing protected copy) and still need that copy, press `Esc` to cancel and retrieve it with `F8` first. |

### How do I continue writing when a manuscript is full?

The bottom bar may show `DOCUMENT_CAPACITY_EXCEEDED`. During Chinese input you may see only 提交未生效 (Text was not entered). Make a note of any text that did not appear, finish composition and press `F6` to save. When you see 已保存 (Saved), press `F2`, then `N` to start a new manuscript. Enter the missing text there.

### How do I keep both my first draft and my revision?

Before a major edit, press `F6`, `Ctrl+S` or `Cmd+S` in the editor to save manually. `F8` retrieves a protected copy if one exists. It cannot browse earlier autosaves.

To keep both drafts, press `F9`, then `E` before you start revising. Copy `DOCUMENT.TXT` to your computer and rename the copy `First draft.txt`. When you finish revising, export again and save the second copy as `Revision.txt`. After each copy, safely eject the drive on your computer before leaving the USB screen on Draftor.

**Before switching off**, finish composition and transfers, return to the editor and wait for the bottom bar to fully display 已保存 (Saved). For other save messages, see [Known issues](KNOWN_ISSUES.md).

### Can I delete manuscripts on a computer using a card reader?

Avoid deleting files on the card. Deleting an exported TXT copy on your computer leaves the original intact. Draftor stores each manuscript in several files. Removing some files may bring back an older version or leave an entry that fails to open. Removing the folder of the manuscript Draftor expects to reopen at startup may prevent the editor from starting.

## Editing and undo

| Task | Limit | What to expect |
|---|---|---|
| Copy or cut | 4,096 bytes at a time, about 1,365 Chinese characters or 4,096 ASCII letters | **An oversized selection leaves the original text and the previous clipboard contents intact.** Select less and copy or cut again before pasting. |
| Delete or replace | 8,192 bytes of removed and inserted text combined per edit, about 2,730 Chinese characters or 8,192 ASCII letters | If the edit is too large, it fails in full and the original text stays in place. Delete long selections in sections. Cuts also have a 4,096-byte limit. |
| Undo and redo＊ | Up to 32 edit records sharing 8,192 bytes of text, about 2,730 Chinese characters or 8,192 ASCII letters | Each edit records both the removed and inserted text. When a new edit would exceed either limit, the oldest records drop out. |
| Find in a manuscript | Up to 256 bytes in Find, about 85 Chinese characters or 256 ASCII letters | Search for a short, distinctive phrase. Press `Enter` for the next match. |
| Rename a manuscript | 1 to 96 bytes in Rename, up to about 32 Chinese characters or 96 ASCII letters | Enter a name. Avoid slashes `/`, backslashes `\` and names already in the manuscript list. |

### Why can replacing text with a shorter passage fail?

Select 2,000 Chinese characters and paste over them. Assume each Chinese character takes 3 bytes.

| Text pasted | Removed and inserted text combined | Result |
|---|---|---|
| 730 Chinese characters | 2,000 + 730 = 2,730 characters, or 8,190 bytes | The replacement fits. |
| 731 Chinese characters | 2,000 + 731 = 2,731 characters, or 8,193 bytes | The edit exceeds the limit by 1 byte. All 2,000 original characters remain. Nothing is pasted. |

### ＊Why can I undo only two of my three pastes?

Undo and redo share the same history. Replacing 1,000 Chinese characters with 500 uses one record holding 1,500 characters. Paste another 1,000 and the two records together hold 2,500 characters, or about 7,500 bytes.

Now consider three consecutive pastes of 1,000 Chinese characters each, without replacing anything. Each paste takes about 3,000 bytes of history. Together they need about 9,000 bytes, more than the available 8,192. You can undo the last two pastes. The first stays in the manuscript.

Press `Ctrl+Z` or `Cmd+Z` to undo. Use `Ctrl+Shift+Z`, `Cmd+Shift+Z` or `Ctrl+Y` to redo. Editing after an undo clears the remaining redo history. Switching manuscripts clears the edit history even if you switch back.

**The clipboard works across manuscripts while Draftor stays on.** Copy a passage in one manuscript, open another and paste it there.

## Chinese input

| Scheme | Limit | What to expect |
|---|---|---|
| Full Pinyin | 64 letters per composition | `wo` uses 2 letters and `zhuang` uses 6. How many characters fit depends on their readings. |
| Xiaohe Shuangpin | 64 letters per composition, enough for 32 complete codes | Each complete code takes two keystrokes. Readings and dictionary entries affect which phrases you can select. |
| Wubi 86 | 1 to 4 keys per code, A to Y | If candidates remain after a full code, press the number beside your choice. |

**After 64 Pinyin letters, Draftor ignores the 65th letter and leaves the composition open.** Finish selecting the current text. Once it appears in the manuscript, resume with the letter sequence that did not fit.

Each row or column holds up to 7 candidates in the editor and Rename, or 6 in Find. The expanded view shows up to 3 rows or columns. Longer words leave room for fewer candidates. Sometimes only one fits in a row or column. In horizontal layout, press period `.` for the next group. In vertical layout, press comma `,` for the next column. Choose a word by its number on screen.

## Personal dictionary and learning

| Task | Limit | What to do |
|---|---|---|
| Add a word | 2 to 8 consecutive Chinese characters, up to 6 Full Pinyin letters per character without tones | Use Full Pinyin or Xiaohe Shuangpin in the editor. Press `Ctrl+J` immediately after typing the word, before moving the cursor, or select an existing word and press `Ctrl+J`. Omit spaces and punctuation. Some rare characters are unsupported. |
| Search 我的词库 (My dictionary) | Up to 4 entries per page and 24 search letters | Finish composition, press `Ctrl+Shift+J`, then `Ctrl+F`. Enter a continuous part of the Full Pinyin or Xiaohe code. Press `Enter` for the next match. |

For example, find 鹿邮 by typing `luyou` in Full Pinyin, `luyz` in Xiaohe or just `uy` from the middle of the code. Search does not expand Pinyin initials, so `ly` will not find this word.

### 试验容量已满 (Dictionary capacity reached)

The personal dictionary holds **4,096 registrations** in total. Each word added on the device uses one slot across both Pinyin schemes. Entries from loaded word packs also count. A word registered both locally and in a pack occupies two slots.

- **Changing a reading** updates the existing entry without taking another slot.
- **Resetting a word’s ranking** clears its learning record and leaves the slot count unchanged.
- **To remove a local word**, select it in My dictionary and press `D`. Check the word, readings and source, then press `Enter` to confirm 移出整个词 (Remove entire word). Successful removal frees the local slot, hides all readings from Pinyin candidates in the editor and clears the shared learning record. Text already in your manuscripts stays intact.

### 记录已满 (Journal full)

This message can appear with fewer than 4,096 registrations. Draftor records additions, reading changes and removals on the card in order. When the dictionary opens, Draftor uses that journal to restore local entries.

The journal holds **65,535 units**. Adding a word or changing its reading normally uses 1 unit. Removing a word needs 2, so removal fails with only 1 unit left. Removal frees no journal space. Earlier words and readings may remain on the card. Keep the original files, back up the entire card and [report the message](https://github.com/Ohhellboy/Draftor/issues).

### Candidate learning

With learning enabled, deliberately choosing a candidate below first place and entering it into the manuscript can count towards a preference. Full Pinyin, Xiaohe Shuangpin and Wubi 86 share preferences for the same entry. The ranking bonus has a ceiling. Other candidates also affect the final order.

## Transfers and keyboards

**Importing a TXT file creates a new manuscript.** Both USB and local Wi-Fi require UTF-8 text. The manuscript can contain up to 65,536 bytes, about 21,800 Chinese characters or 65,536 ASCII letters. Split longer files into chapters on your computer first.

Draftor strips any initial byte order mark (BOM) and normalizes line breaks before measuring the text. The original file also has a size limit of 131,075 bytes.

| Feature | Limit | What to do |
|---|---|---|
| USB file reception | The 512 KiB temporary drive includes filesystem overhead. Up to 32 eligible TXT manuscripts per listing | You can import 1 manuscript per session. More than 32 eligible files make the entire listing fail. Copy just the file you want to import. |
| Local Wi-Fi transfers (experimental) | Up to 2 devices on the hotspot, 1 connection handled at a time | Transfer from one device at a time. Draftor closes the connection after more than 15 seconds without a recorded progress update or more than 120 seconds in total. |
| Bluetooth keyboards | Up to 3 remembered Bluetooth Low Energy (BLE) keyboards, 1 in use | Disconnect the current keyboard before switching. The oldest pairing is replaced only after a 4th keyboard pairs successfully. |

**USB imports.** The `Inbox` drive on your computer is temporary. After copying, safely eject it on the computer, then select a manuscript to import on Draftor. Keep the originals on your computer.

**If the local page keeps loading without displaying anything**, try refreshing the browser. If you were importing a file or Wi-Fi disconnected, check the manuscript list first to avoid importing the same file twice.

**Leaving the Wi-Fi page and switching off the hotspot are separate actions.** Pressing `Esc` returns to the editor and leaves the hotspot on. To turn it off, press the letter `O` on the Wi-Fi page. From the editor, press `F10` first to return to that page. Turn the hotspot off before using USB. The two transfer modes cannot run together.

**When reporting an issue**, describe the steps and the message on screen. Keep manuscripts, personal dictionaries and card backups private.
