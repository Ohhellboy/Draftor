# Installing Draftor Alpha 3.1 on Waveshare

[简体中文](INSTALL.zh-CN.md) | **English**

**Waveshare ESP32-S3-RLCD-4.2** only (non-touch, monochrome ST7305 reflective LCD, 16 MB flash). The display is rotated 180°, with USB-C and microSD at the top.

[Upgrade from Alpha 3](#upgrade) · [First installation](#newcard)

If you only want to move your files to a new card, follow [Replacing the card](CARD.md). You can leave the firmware in place.

<a id="upgrade"></a>

## Upgrade from Alpha 3 to Alpha 3.1

<a id="backup"></a>

**Keep your original card. Only the firmware on the board needs updating.** Choose 从 Alpha 3 升级 (Upgrade from Alpha 3) in the [web installer](https://draftor.tcssn.org/#upgrade). It supports public Alpha 3 with the matching bootloader and B layout, active app0 only. Only the App is replaced. Settings and pairing are retained. If the check fails, stop. Do not switch to first installation.

### 1. Save your manuscript in Alpha 3

Finish typing, end transfers and return to the editor. If learning is on, press `Ctrl+F6` once. Some keyboards also require `Fn`. Switch off when you see `Saved; safe power off`. If you edited the text after pausing learning, press `F6` and wait for the save to finish before switching off.

### 2. Back up the entire card

With power off, remove the card. Copy everything, including hidden files and folders, to a new folder on your computer. Check the backup and safely eject the card. Exporting TXT alone leaves out learning history. Leave the original files in place.

### 3. Install Alpha 3.1

Set the card aside. Disconnect USB and remove the battery. Hold button 1 as you connect a USB data cable, then release it. Click 安装草稿机 (Install Draftor) and select the Waveshare serial port. Leave the battery out and USB connected until you see Installation complete. Then unplug the cable.

### 4. Reinsert the card and check your manuscripts

With power off, insert the original card. Skip the resource download and leave the backup on your computer. Leave button 1 released. Connect power. If Draftor does not start, press button 2 briefly. If 检查学习记录 (Checking learning history) appears, keep the power on and the card in place until the check finishes. In the editor press `F2` to see your manuscripts.

### What happens to my learning history?

If the card has no Alpha 3.1 personal data, Draftor imports compatible Alpha 3 history automatically. It keeps the original records. Each version then stores changes separately. Valid Alpha 3.1 data takes priority, even if you have cleared the history.

If you see 学习未继承，原记录保留 (History not imported, originals retained), keep the card and backup. Avoid renaming, merging or overwriting folders.

**Saving after the upgrade.** In the editor press `F6`, `Ctrl+S` or `Cmd+S` to save manually. `Ctrl+F6` only pauses or resumes learning. Finish typing and transfers, then switch off when the editor shows 已保存 (Saved).

<a id="newcard"></a>

## First installation

On your computer, confirm that the [web installer](https://draftor.tcssn.org/) offers a first installation of Alpha 3.1 for the non-touch Waveshare board. **First installation erases all internal flash, including firmware, settings and pairing. Back up first and remove the TF card.**

### 1. Prepare the card

Start with a blank microSD card. Click Download card files and extract the archive. Put `HANIME` and `WAVESHARE_R7_L1_AREV1_RES_20261112` directly at the root of the card, then eject it safely. Draftor creates the manuscript and learning folders for you.

### 2. Install the firmware

Disconnect USB and remove the battery. Hold button 1 as you connect a USB data cable, then release it. Click 安装草稿机 (Install Draftor) and select the Waveshare serial port. Leave the battery out and USB connected until you see Installation complete. Then unplug the cable.

### 3. Insert the card and pair a keyboard

Insert the prepared card with the power off. Leave button 1 released. Connect power. If Draftor does not start, press button 2 briefly. Put a Bluetooth Low Energy (BLE) keyboard in pairing mode and follow the prompts. Press `F2` to open the list of manuscripts, then `F1` for help.

**Separate resource downloads.** You can also download the [dictionary and fonts](https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.2.1/Draftor_v0.1.0-alpha.2.1_Resources.zip) and the [learning index](https://github.com/Ohhellboy/Draftor/releases/download/v0.1.0-alpha.3/Draftor_v0.1.0-alpha.3_WAVESHARE_RLCD42_LearningIndex.zip) separately. Take the two folders listed above from the respective `Resources` folders and put them at the root of the card.

---

**Manual installation.** Select the firmware on the [Waveshare Alpha 3.1 release page](https://github.com/Ohhellboy/Draftor/releases/tag/v0.1.0-alpha.3.1) and follow the [manual installation guide](MANUAL_INSTALL.md). GitHub’s automatic Source code archives contain source files only.

[Release notes](RELEASE_NOTES.md) · [Replacing the card](CARD.md) · [User guide](USAGE.md) · [Keyboard reference](KEYBOARD.md)
