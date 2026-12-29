# Keyboard reference · Waveshare Alpha 3 and Alpha 3.1

[简体中文](KEYBOARD.zh-CN.md) · **English** · [Waveshare Alpha 3.1 capacity and usage limits](LIMITS.md)

A plus sign joins keys held together. An arrow between steps means press in order, as in `F9` → `E`. Some keyboards require `Fn` for function keys. Use `Cmd` where listed.

[Look up a key](#by-key) · [Before and after upgrading](#versions) · [Editing and navigation](#body) · [Chinese composition and candidates](#ime) · [Chinese punctuation in the editor](#punct) · [Manuscript list, Trash and help](#files) · [Rename and Find](#fields) · [Adding and managing words](#words) · [Save and recovery prompts](#restore) · [USB and local Wi-Fi](#transfer)

<a id="versions"></a>

## Before and after upgrading

In Alpha 3.1, finish input and transfers, then return to the editor. Switch off once the bottom bar fully shows 已保存 (Saved), including after autosave.

| Screen or state | Keys | Action |
|---|---|---|
| Alpha 3 · editor | `F6`, `Ctrl+S`, `Cmd+S` | Save the current manuscript. With learning on, use the next row to finish saving history. |
| Alpha 3 · learning on | `Ctrl+F6` | After input and transfers, press once to save and pause learning. Switch off at `Saved; safe power off`. |
| Alpha 3 · learning paused | `Ctrl+F6` | Resume learning. Skip this if shutting down. |
| Alpha 3.1 · editor | `F6`, `Ctrl+S`, `Cmd+S` | Keep a manual save of text and position. Process pending writes and leave learning as set. |
| Alpha 3.1 · editor | `Ctrl+F6` | Pause or resume learning without requesting a manual save. |
| Alpha 3.1 · editor | `Ctrl+J`, `Ctrl+Shift+J` | In either Pinyin scheme, add a word or manage the dictionary. |
| Both · editor | `F7`, `F8` | `F7` shows manual saves. `F8` retrieves a protected copy if available. |
| Alpha 3.1 · manual save prompt | `Tab` | Switch between the latest and an earlier manual save if available. |

<a id="body"></a>

## Editing and navigation

Both versions, outside composition. `Page Up` and `Page Down` have no paging command in the editor. Use Left and Right to page through the manuscript list.

| Screen or state | Keys | Action |
|---|---|---|
| Editor | `←`, `→`, `↑`, `↓` | Move the cursor following the layout. |
| Editor | `Shift+Arrow` | Extend or shrink the selection. |
| Selection active | `Esc` | Clear the selection and keep the text. |
| Editor | `Home`, `End` | Go to the start or end of the logical line. Soft wraps do not count. |
| Editor | `Shift+Home`, `Shift+End` | Extend the selection to the start or end of the logical line. |
| Editor | `Ctrl+Home`, `Ctrl+End` | Go to the start or end of the manuscript. |
| Editor | `Ctrl+Alt+↑`, `Ctrl+Alt+↓` | Go to the start or end of the manuscript. |
| Editor | `Backspace` | Delete the preceding character or the selection. |
| Editor | `Delete` | Delete the following character or the selection. |
| Editor | `Enter`, `Tab`, `Space` | Insert a line break, tab or space respectively. |
| Editor | `Ctrl+A`, `Cmd+A` | Select the whole manuscript. |
| Selection active | `Ctrl+C`, `Cmd+C` | Copy the selection. |
| Selection active | `Ctrl+X`, `Cmd+X` | Cut the selection. |
| Editor | `Ctrl+V`, `Cmd+V` | Paste, replacing any selection. |
| Editor | `Ctrl+Z`, `Cmd+Z` | Undo. |
| Editor | `Ctrl+Shift+Z`, `Cmd+Shift+Z`, `Ctrl+Y` | Redo. |
| Editor | `Ctrl+N`, `Cmd+N` | Create a manuscript. Respond to any prompt about the current one. |
| No active manuscript | `N` | Create a manuscript. |
| Editor | `F2`, `Ctrl+O`, `Cmd+O` | Open the manuscript list. |
| Editor | `F3` | Show statistics. Press again or use `Esc` to close. |
| Editor | `F4` | Switch between horizontal and vertical writing. |

<a id="ime"></a>

## Chinese composition and candidates

Both versions. Use the numbers displayed in the active row or column. While composing, arrows and deletion keys act on the input first.

| Screen or state | Keys | Action |
|---|---|---|
| No composition | `Caps Lock` | Switch between Chinese and direct English input. |
| Chinese input | `Ctrl+Space`, `Cmd+Space` | Cycle through Full Pinyin, Xiaohe Shuangpin and Wubi 86. Finish composition first. |
| Chinese input | `A–Z` | Type the code for the active scheme. |
| Visible candidates | `1–7` | Choose a displayed number in the active group. Find shows up to six. |
| Visible candidates | `Space`, `Enter` | Choose the current candidate. Continue if input remains. |
| Horizontal · initial row | `←` | Enter code editing. |
| Horizontal · browsing | `←`, `→` | Move to the previous or next item. |
| Horizontal · browsing | `↑`, `↓` | Move to the preceding or next row. |
| Horizontal · candidates | Comma or `-` | Previous group. |
| Horizontal · candidates | Full stop or `=` | Next group. |
| Vertical · initial column | `↑` | Enter code editing. |
| Vertical · browsing | `↑`, `↓` | Move within the column. |
| Vertical · candidates | `←` | Expand the candidates, then move to the next column. |
| Vertical · candidates | Comma or `-` | Next column. |
| Vertical · candidates | Full stop or `=` | Previous column. |
| Horizontal · code editing | `←`, `→`, `↓` | Move left or right. Down loads candidates for the marked range. |
| Vertical · code editing | `↑`, `↓`, `←` | Move up or down. Left loads candidates for the marked range. |
| Composing | `Backspace` | Remove the final code letter. |
| Code editing | `Backspace`, `Delete` | Delete the code letter before or after the cursor. |
| Code editing | `Space`, `shown number` | Choose a candidate. `Enter` does not submit while editing the code. |
| Composing in the editor | `Esc` | Step back to the code or cancel composition. Letters may remain after the first press. |
| Submission failed | `Space`, `Esc` | If the prompt offers a retry, press Space to retry or `Esc` to edit. Avoid resubmitting an uncertain result. |
| Editor · learning on | `Ctrl+1` to `Ctrl+7` | Use a displayed number to clear that entry’s shared learning history. Keep the entry. |

<a id="punct"></a>

## Chinese punctuation in the editor

Both versions, Chinese manuscript text outside composition. Keys refer to physical positions. Use left `Alt` for explicit quotes. This table excludes Rename and Find.

| Screen or state | Keys | Action |
|---|---|---|
| Basic marks | `,`, `.`, `;`, `Shift+;` | Insert ， 。 ； ： respectively. |
| Sentence endings | `Shift+1`, `Shift+/` | Insert ！ ？ respectively. |
| Enumeration comma | `\` or UK `#` position | Insert 、. |
| Parentheses | `Shift+9`, `Shift+0` | Insert （ ）. |
| Brackets | `[`, `]` | Insert 【 】. |
| Corner brackets | `Shift+[`, `Shift+]` | Insert 「 」. |
| Title marks | `Shift+,`, `Shift+.` | Insert 《 》. |
| Ellipsis and dash | `Shift+6`, `Shift+-` | Insert …… or ——. |
| Automatic direction | `'`, `Shift+'` | Choose single or double quotes. Opening and closing depend on matching marks before the cursor. |
| Explicit double quotes | `Left Alt+[`, `Left Alt+]` | Insert “ ”. |
| Explicit single quotes | `Left Alt+Shift+[`, `Left Alt+Shift+]` | Insert ‘ ’. |
| Double corner brackets | `Left Alt+Shift+,`, `Left Alt+Shift+.` | Insert 『 』. |

<a id="files"></a>

## Manuscript list, Trash and help

Both versions. Rename, move to Trash and open act on the selected item. Recovery and export act on the open manuscript. Return to the editor to save.

| Screen or state | Keys | Action |
|---|---|---|
| List or Trash | `↑`, `↓` | Select the previous or next item. |
| List or Trash | `←`, `→` | Previous or next page. |
| List | `Enter` | Open the selected manuscript. |
| List | `N` | Create a manuscript. |
| List | `R` | Rename the selected manuscript. |
| List | `D`, `Delete` | Request a move to Trash. `Enter` confirms, `Esc` cancels. |
| List | `T` | Open Trash. |
| Trash | `Enter` | Return the selected item to the list without opening it. |
| Trash | `T`, `Esc` | Return to the list. |
| List or Trash | `Ctrl+O`, `Cmd+O` | Return to the regular list. |
| List or Trash | `L` | Request the most recent save of the open manuscript. Check before confirming. |
| List or Trash | `F7`, `F8` | Request the open manuscript’s manual save or protected copy. |
| List or Trash | `U`, `I`, `W` | Export the current manuscript, import TXT or open Wi-Fi. |
| List or Trash | `F9`, `F10` | Open the USB menu or Wi-Fi page. |
| List or Trash | `F4` | Change the manuscript layout. |
| List or Trash | `F1`, `Ctrl+/`, `Cmd+/` | Open help for this screen. |
| Help | `←`, `→`, `Esc` | Page left or right. `Esc` closes help. |
| List | `Esc`, `F2` | Return to writing. |
| Trash | `F2` | Close the list. |

<a id="fields"></a>

## Rename and Find

Both versions. Check the active field and whether composition is in progress. Letters do not trigger list commands.

| Screen or state | Keys | Action |
|---|---|---|
| Rename | `←`, `→`, `Home`, `End` | Move through the name or to its start or end. |
| Rename | `Shift+←`, `Shift+→`, `Shift+Home`, `Shift+End` | Extend or shrink the selection in the name. |
| Rename | `Ctrl+A`, `Cmd+A` | Select the entire name. |
| Rename | `Backspace`, `Delete` | Delete before or after the cursor, or remove the selection. |
| Rename | `R`, `D`, `N`, `T` | Type letters or Chinese codes in the name field. |
| Rename | `Enter` | Choose a candidate while composing. Press again once composition ends to save the whole name. |
| Rename | `Esc` | Cancel the entire rename and retain the old name. |
| Editor | `Ctrl+F`, `Cmd+F` | Finish composition and open Find. |
| Find · horizontal | `←`, `→` | Move the query cursor. Hold `Shift` to select. |
| Find · vertical | `↑`, `↓` | Move the query cursor. Hold `Shift` to select. |
| Find | `Home`, `End` | Go to the start or end of the query. Hold `Shift` to select. |
| Find | `Ctrl+A`, `Cmd+A` | Select the entire query. |
| Find | `Backspace`, `Delete` | Delete before or after the cursor, or remove the selection. |
| Find | `Enter`, `Shift+Enter` | After composition, find the next or previous match and wrap at either end. |
| Find | `Ctrl+I` | Toggle English case sensitivity. |
| Find | `Esc`, `Ctrl+F`, `Cmd+F` | Cancel unfinished composition first. Otherwise close Find. |

<a id="words"></a>

## Adding and managing words

Waveshare Alpha 3.1 only, in either Pinyin scheme in the editor. `Ctrl+number` clears learning history only. Removing a whole word requires confirmation.

| Screen or state | Keys | Action |
|---|---|---|
| Just entered characters | `Ctrl+J` | Without moving the cursor, take the last two characters into Add to device. |
| Adding recent text | `2–8` | Set the length within the available run of characters. |
| Existing selection | `Ctrl+J` | Take 2–8 consecutive Chinese characters selected with `Shift+Arrow`. |
| Reading editor | `←`, `↑` | Previous character. |
| Reading editor | `→`, `↓`, `Space`, `Tab` | Next character. |
| Reading editor | `A–Z`, `Backspace` | Enter Full Pinyin without tones or delete the last letter. |
| Reading editor | `Enter`, `Esc` | Check the word and reading, then confirm or cancel. |
| Editor · composition finished | `Ctrl+Shift+J` | Open My dictionary. |
| My dictionary | `↑`, `↓`, `←`, `→` | Up and Down select words. Left and Right change pages. |
| My dictionary | `Enter`, `Esc` | View details or go back one level. |
| My dictionary | `Ctrl+F` | Open dictionary search. |
| Dictionary search | `A–Z`, `←`, `→` | Type a Full Pinyin or Xiaohe code. Move the cursor left or right. |
| Dictionary search | `Ctrl+A`, `Backspace`, `Delete` | Select all, or delete before or after the cursor or remove a selection. |
| Dictionary search | `Enter`, `Esc` | Find the next match or return to the dictionary list. |
| Word added on device | `R` | Edit the reading, then confirm or cancel. |
| My dictionary | `D` | Select a user entry and open the removal prompt. |
| Editor · learning on | `Alt+1` to `Alt+7` | Open the removal prompt for a user or system word of 2–8 consecutive Chinese characters. |
| Remove entire word | `Enter`, `Esc` | Confirm or cancel. Confirmation hides all Pinyin readings in the editor and clears shared history. Existing text stays intact. |

<a id="restore"></a>

## Save and recovery prompts

Waveshare Alpha 3.1. Save manually with `F6`, `Ctrl+S` or `Cmd+S`. `F7` retrieves manual saves. `F8` retrieves a protected copy if available.

| Screen or state | Keys | Action |
|---|---|---|
| Manual save prompt | `Tab` | Switch between the latest and earlier manual saves if available. |
| Load prompt | `Enter`, `Esc` | Load or cancel. Check any warning about replacing the protected copy. |
| After manual recovery | `F6` | Check the text and position, then keep this version. |
| After manual recovery | `F8` | Check the protected copy if available. After retrieval press `F6` to save. |
| Keep before leaving | `↑`, `↓` | Choose keep, discard recovery or return to editing. Discard reopens the latest saved text. |
| Keep before leaving | `Enter`, `Esc` | Apply the selected action or return to editing. |
| Replacement prompt | `Enter`, `Esc` | Replace the version named in the prompt or cancel and retain it. |
| Version conflict | `Tab` | Switch read-only previews of manual and automatic versions. |
| Version conflict | `Esc`, `Enter` | Toggle full text and preview details. |
| Version conflict | `F7`, `F2` | Request the manual version or leave for now. |
| Version conflict | `F6` | Keep the displayed version. After success use `F8` to retrieve the other. |

<a id="transfer"></a>

## USB and local Wi-Fi

Both versions. Use one transfer method at a time. Turn off the hotspot before using USB. Eject the drive safely on the computer before ending a USB transfer.

| Screen or state | Keys | Action |
|---|---|---|
| Editor | `F9` | Open the USB transfer menu. |
| USB menu | `E`, `U` | Expose the current manuscript as `DOCUMENT.TXT` on a read-only drive. |
| USB menu | `I` | Open the temporary 512 KiB Inbox. |
| After safe ejection | `↑`, `↓`, `Enter` | Select a received TXT file and press Enter to create a manuscript. |
| Import successful | `Enter`, `Esc` | Open the new manuscript or return to the original. |
| Creation uncertain | `R` | If an operation number exists, check its result before importing again. |
| USB screen | `Esc` | Cancel or exit. Safely eject any mounted drive on the computer first. |
| Editor | `F10` | Open the local Wi-Fi page. Reopen it if the hotspot is already on. |
| Wi-Fi page | `Tab` | Switch between the hotspot and web address QR codes. |
| Wi-Fi page | `P` | Show manual connection details. Press again for the connection code. |
| Wi-Fi page | `Esc` | Return to writing and leave the hotspot on. |
| Wi-Fi page | `O` | Turn off the hotspot. If you left the page, reopen it with `F10`. |

<a id="by-key"></a>

## The same key on different screens

Unmarked entries apply to both versions. Rows labelled 3.1 apply only to Alpha 3.1. See the screen tables for conditions and confirmation steps.

| Key | Screen | Action |
|---|---|---|
| `R` | Manuscript list | Rename the selected manuscript |
| `R` | My dictionary · 3.1 | Edit the reading of a word added on this device |
| `R` | USB creation uncertain | Check this import if it has an operation number |
| `R` | Rename or Find | Enter a letter or code |
| `R` | Dictionary search · 3.1 | Enter the letter r in a query |
| `D` | Manuscript list | Request a move to Trash |
| `D` | My dictionary · 3.1 | Request removal of the entire word |
| `Delete` | Editor, Rename or Find | Delete the selection or following character |
| `Delete` | Manuscript list | Request a move to Trash |
| `Enter` | Editor, no composition | Start a new line |
| `Enter` | Candidate selection | Select or commit |
| `Enter` | Manuscript list | Open a manuscript |
| `Enter` | Trash | Return the item to the list and leave it closed |
| `Enter` | Rename after composition | Save the entire name |
| `Enter` | Find after composition | Go to the next match |
| `Tab` | Editor | Insert a tab |
| `Tab` | Reading editor · 3.1 | Move to the next character |
| `Tab` | Manual save prompt · 3.1 | Switch versions if an earlier save exists |
| `Tab` | Version conflict · 3.1 | Switch between automatic and manual previews |
| `Tab` | Wi-Fi page | Switch QR codes |
| `Ctrl+F6` | Alpha 3 · learning on | Save and pause learning. Press again to resume |
| `Ctrl+F6` | Alpha 3.1 · editor | Pause or resume learning only |
| `Ctrl+F` | Editor | Search the manuscript |
| `Ctrl+F` | My dictionary · 3.1 | Search by code |
| `Esc` | Rename | Cancel the entire rename |
| `Esc` | Find | Cancel composition first, otherwise close Find |
| `Esc` | Wi-Fi page | Return to writing with the hotspot still on. Use `O` on that page to turn it off |

[Release notes](RELEASE_NOTES.md) · [Installation](INSTALL.md) · [User guide](USAGE.md) · [Keyboard reference](KEYBOARD.md)
