# R14 single-button candidate

Base source: `be3ca2c906e576d97abfadc881ab117ebf0a60de` (published R13.2).
Firmware remains the exact pinned Waveshare Alpha 3 release; `pins.js` is unchanged.

On Node >=22, run `npm ci`, `npm test`, then
`node tools/build-r14.mjs dist-r14-candidate1` from `web-installer/`.
The builder verifies all release inputs and creates a new directory. It does not
overlay or publish the formal homepage. The corresponding-source ZIP includes
source, locks, pinned firmware, tests, original licenses and the factory test input.
The factory file SHA-256 is pinned by the source packager.

Create an independent synthetic browser tree with
`node tools/build-r14-test.mjs dist-r14-candidate1 dist-r14-software-final`.
Serve it with `node tools/serve-r14.mjs dist-r14-software-final 4174`, then run
`node tools/test-r14-browser.mjs http://127.0.0.1:4174/ /absolute/evidence/path`.
This exercises the unchanged production JavaScript against an independent ROM
fixture, records native user activation, prohibits additional dialogs, and checks
five initial states plus selection cancellation, connection, network, write,
verification and close failures. Held fixture operations check actual CSS motion
and its removal at terminal states. Help links open new tabs with local images.
No synthetic test tree or injection script may be published.

The automatic route is opt-in and restricted to candidate + clean-install +
selected-device identity binding. It uses the live full-ROM MD5 as a consistency
fingerprint, never as a claim that a backup was saved. Legacy backup and recovery
paths retain their original gates. Download verification, chip/16 MiB/security
checks, identity, stale-state checks, pinned write regions, full initialization
and protected-region verification remain active. The ROM sequence is unchanged;
the writer adds progress callbacks after acknowledged FLASH_DATA commands.
Progress excludes 1024-byte transfer padding and sums the real bytes of all images.
Each FLASH_BEGIN is presented as clearing the old system, and each verification
hides progress. Download and write bars are explicitly labelled by phase. When
the phase reaches its real byte total the bar is hidden, rather than rounding or
capping a fake overall percentage. The same render starts a waiting indicator
and the message `请耐心等待，请保持 USB 线连接。`. All automatic stages without
byte progress use that indicator. Selection still asks the user to select and
connect; terminal and unexpected exits stop animation. No timeouts were changed.
Only successful verification and serial close show the full completion bar and 100%.

Only independent verification followed by successful serial close produces
`100%　安装完成。现在可以拔下 USB 线。`. A close failure is terminal failure.
There is no automatic retry, reconnect, reset, backup capture, file picker,
recovery-tool download or additional confirmation during normal installation.
An exact Alpha 3 app0 device uses the app-only route; factory, unknown, blank and
interrupted/unrecognized images use clean installation after device checks.
Flash completion does not claim normal-boot or Windows physical-device acceptance.

The native Serial chooser does not expose whether its list is empty. A cancelled
chooser therefore does not automatically show the diagram. The tester must choose
“连接窗口里没有设备” to reveal help. Never use `getPorts()` (previous grants) as
proof that the chooser's available-device list is empty.
The simple front diagram uses 1 = BOOT, 2 = PWR, 3 = KEY, with the connector edge
upwards and buttons on the left. See `HELP_SOURCES.md` for visual orientation
references. Both help pages use this numbering. The battery removal warning is
always visible immediately before the installation button, without a checkbox.

`public/tf-download.json` is the sole Baidu share configuration. The build puts its
HTTPS URL (including extraction code) directly in the HTML, independent of the
installer and Clipboard API. The supplied QR image is copied unchanged. Copying
the code is optional; a denied clipboard permission explains manual copying and
cannot block installation. The new-card text is the user's approved numbered
instructions, with a plainly labelled directory diagram instead of a fabricated
Windows Explorer screenshot. Both exact root folder names are shown. The old-card
notice uses the user's wording asking for a backup first; no backup workflow was
added. Card preparation is distinct from Flash installation. The Windows and
power-on help pages and their images are explicitly copied by the builder.

Update only `/candidates/r14-20261205/`, preserving every other Pages path.
Record the commit and HTTPS checks. The formal homepage remains R13.2.
The user reported Mac Chrome installation, unplugged normal boot and TF loading
success on source `9314e4a512ab`; see `MAC_9314_ACCEPTANCE.json`. The current UI
regression is a separate record and does not claim a hardware rerun.
Windows physical-device acceptance remains pending. Production replacement waits
for that result. Do not infer hardware acceptance from synthetic software tests.
