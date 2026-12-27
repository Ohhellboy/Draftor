# Draftor Alpha 3.1 · 手动安装

微雪非触控版 ST7305。先读[配卡和备份步骤](INSTALL.zh-CN.md)。升级时用公开 Alpha 3 包中的原 App 作为 previous-app.bin，额外核验当前映像。

## 准备设备和备份

下载并解压 `Draftor_v0.1.0-alpha.3.1_WAVESHARE_RLCD42_Firmware.zip`。其中 `Firmware/app.bin` 仅含 App，共 4,167,920 字节，SHA-256 为 `713db0211a04af75df5415e14749876eb6e2d374704d348775a11a5bb95958c3`。首次安装使用同包的通用 bootloader、分区表与 OTA 初始数据。

先在原固件保存文稿及学习记录，正常结束传输，断电后取出 TF。将自己的文稿、学习目录和现有设备 Flash（包括设置和配对）的可恢复备份私下保存并核验。`--backup-confirmed` 表示这一步已完成。断开 USB 后取下电池，安装期间不要装回。核对实物板型，断开其他开发板，按住 BOOT 接入 USB，约两秒后松开。

安装 Python 3.11+，在虚拟环境运行 `python -m pip install esptool==5.3.1`。在含有 `Firmware/` 的目录执行以下命令。将 `PORT` 设为本机实际串口，读出并核对本板 MAC，再把它设为 `MAC`。串口、MAC 与结果目录只在本机使用。

```sh
python -m esptool --chip esp32s3 --port "$PORT" --before no-reset --after no-reset --no-stub read-mac
```

核对后设置 MAC。下列只读命令用于兼容更新。首次安装请跳至「全新安装」。

```sh
python Firmware/install_firmware.py --firmware Firmware --board WAVESHARE_RLCD42 --port "$PORT" --expected-mac "$MAC" --mode update --output private-plan
```

## 兼容更新

上面的计划只读检查固件、芯片、16 MiB Flash、安全状态、板上实际分区表和 OTA 状态。安装器只接受兼容布局与能明确选择的活动 App；可能是 app0 或 app1。检查输出，再执行一次更新，结果写入另一个新目录。下例需先准备好上一版原件，以 `--current-app previous-app.bin` 进行额外比对。

```sh
python Firmware/install_firmware.py --firmware Firmware --board WAVESHARE_RLCD42 --port "$PORT" --expected-mac "$MAC" --mode update --output private-update --current-app previous-app.bin --execute --backup-confirmed
```

更新只写活动 App 并独立校验，保留已有 NVS、键盘配对和 TF 内容。遇到分区、安全状态或校验异常就保留现场和私有日志。

## 全新安装

首次安装另用 `--mode fresh`。先执行只读计划。选择执行后将**擦除整片内部 Flash**，旧固件、内部设置及配对均会被清除。确认已备份，再主动加上擦除参数。更新失败时不要转入此流程。本版首装验证为离线夹具和通用构建文件核对；全新空板首装尚未实测。

```sh
python Firmware/install_firmware.py --firmware Firmware --board WAVESHARE_RLCD42 --port "$PORT" --expected-mac "$MAC" --mode fresh --output private-fresh-plan
python Firmware/install_firmware.py --firmware Firmware --board WAVESHARE_RLCD42 --port "$PORT" --expected-mac "$MAC" --mode fresh --output private-fresh --execute --backup-confirmed --allow-erase
```
