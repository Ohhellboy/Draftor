# Draftor Alpha 3.1 · Manual installation

Waveshare ST7305 non-touch only. Read [card and backup instructions](INSTALL.md) first. For an Alpha 3 update, use its published app.bin as previous-app.bin.

## Files and identity

Use `Draftor_v0.1.0-alpha.3.1_WAVESHARE_RLCD42_Firmware.zip`. Its `Firmware/` contains `app.bin`, `bootloader.bin`, `partitions.bin`, `boot_app0.bin`, `FIRMWARE_MANIFEST.json`, `install_firmware.py` and `check_install.py`. The [target manifest](../release/alpha3.1/WAVESHARE_RLCD42.json) is authoritative; the old original-board digest is historical only. ELF and private device logs are not release assets.

The separate `app.bin` is a 4,167,920-byte application image. Its SHA-256 is `713db0211a04af75df5415e14749876eb6e2d374704d348775a11a5bb95958c3`. Extract the firmware ZIP, then run the following commands from the directory containing `Firmware/`. Install Python 3.11+ and esptool **5.3.1** in a virtual environment (`python -m pip install esptool==5.3.1`). Use that environment's `python` below. Identify your intended serial port explicitly; never select an arbitrary first port. The ROM route uses `--no-stub --before no-reset --after no-reset` because USB-Serial/JTAG stub reads were unreliable in this setup.

Save documents and safely eject/exit any transfer. Disconnect power completely, remove the TF card and battery, hold BOOT while attaching USB, then release BOOT after about two seconds. Disconnect other boards. Disconnect USB and remove the battery before entering download mode. Keep it out during installation. Read the ROM MAC with the explicit port and record it privately:

```sh
python -m esptool --chip esp32s3 --port "$PORT" --before no-reset --after no-reset --no-stub read-mac
```

Set `PORT` to the actual port and `MAC` to the identity just checked against your physical board. ROM identity cannot prove wiring. The installer accepts no built-in MAC, guesses no port, rejects unknown security state, Secure Boot and Flash Encryption, and never forces eFuses.

## Backups and read-only plan

After setting PORT and MAC, use the update plan only for compatible updates. For first installation, use the fresh plan below.

Keep verified existing Flash/settings/pairing backups and independent document/TF copies privately before a write. Do not overwrite a prior backup or treat a truncated read as complete. If a backup does not exist, acquire and verify it before using `--backup-confirmed`; that flag is an acknowledgement, not an automatic backup. Existing verified backups need not be recopied. Whole-card hashes are optional, not an installation gate. Never publish Flash/NVS or pairing material.

```sh
python Firmware/install_firmware.py --firmware Firmware --board WAVESHARE_RLCD42   --port "$PORT" --expected-mac "$MAC" --mode update --output private-plan
```

Default mode only checks files/device and reads actual partition/OTA metadata. Every output directory must be new and is private. The tool validates all four files and target label, fixed B partition bytes, security and 16 MiB Flash. Update selects the actual supported active app slot (app0 or app1); ambiguous, pending, rollback or incompatible OTA/layout states stop. A read-only plan does not authorize writing.

## Compatible update — App only

After the plan and backups pass, execute with a different output directory. Optionally provide the exact previous App to independently verify what is currently installed:

```sh
python Firmware/install_firmware.py --firmware Firmware --board WAVESHARE_RLCD42   --port "$PORT" --expected-mac "$MAC" --mode update --output private-update   --current-app previous-app.bin --execute --backup-confirmed
```

Omit `--current-app` only if no exact previous App is available; do not substitute another board's image. Update writes and independently verifies only the selected App. It does not change bootloader, partitions, OTA metadata, NVS, pairing or TF. Any failure is STOP: preserve the log and device state, no automatic retry or forced reboot.

## Fresh installation — separate destructive mode

Fresh installs use the same target's four files at `0x0`, `0x8000`, `0xe000`, `0x10000`. They erase **all internal Flash**, including old firmware, settings and pairing; they do not format TF. This route is not an update shortcut and was fixture-tested, not tested on a new empty board in this qualification.

First run the plan with `--mode fresh` and a new output directory. Only after checking backup and deliberate erase intent, use:

```sh
python Firmware/install_firmware.py --firmware Firmware --board WAVESHARE_RLCD42   --port "$PORT" --expected-mac "$MAC" --mode fresh --output private-fresh-plan
python Firmware/install_firmware.py --firmware Firmware --board WAVESHARE_RLCD42 --port "$PORT" --expected-mac "$MAC" --mode fresh --output private-fresh --execute --backup-confirmed --allow-erase
```

Do not use fresh on an existing compatible board merely because update refuses an unknown state. Both modes finish with independent verification and remain in download mode (`VERIFIED_BOOT_PENDING`). No reset is issued.
