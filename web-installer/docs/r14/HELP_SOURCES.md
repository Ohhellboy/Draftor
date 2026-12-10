# R14 help and UI update, 2026-12-09

This update starts at source `9314e4a512abd2c897cf78368159cef1b9d3d515`.
The installer, serial protocol, firmware and TF ZIP remain unchanged.

## Hardware orientation and numbering

The front SVG is an original vector diagram. It is not a flipped board photograph.
Official references checked visually on 2026-12-09:

- https://docs.waveshare.net/ESP32-S3-RLCD-4.2/
- Rear hardware photo: https://docs.waveshare.net/assets/images/ESP32-S3-RLCD-4.2-HW-05480c2dafaac9451f2293edabeaeafb.webp
- Front/rear/side dimensional photos: https://docs.waveshare.net/assets/images/ESP32-S3-RLCD-4.2-ProductSize-15ee5bf4861e7963ca32409a7fdb4d00.webp

With the connector edge upwards and the screen facing the reader, the buttons
are on the LEFT, numbered from top down: 1 = BOOT, 2 = PWR, 3 = KEY.
TF is left of the USB socket. Starting from the official rear photo, rotating
clockwise puts the connectors on top and buttons on the right; changing to
the front viewpoint mirrors left/right. The front and side dimensional photos
were used to cross-check the connector edge. No claim of physical inspection
by Codex is made.

Power instructions follow the non-touch ESP32-S3-RLCD-4.2 FAQ:
https://docs.waveshare.net/ESP32-S3-RLCD-4.2/FAQ/
It states short PWR for on, long PWR for off, and a first Type-C power connection
after fitting a battery. User confirmation of normal boot and TF loading is
recorded separately; it does not independently confirm every button sequence.

## Windows example

The original Chinese screenshot is packaged unchanged from:
https://docs.espressif.com/projects/esp-techpedia/zh_CN/latest/_images/check-device-controller.png

Source page and attribution:
https://docs.espressif.com/projects/esp-techpedia/zh_CN/latest/esp-friends/get-started/try-firmware/try-firmware-usb-driver.html

Red circles are separate SVG overlays matched to the original 781 × 919 image.
COM53 is explicitly an example. This screenshot is not Windows board acceptance.
The help does not instruct novices to install drivers.

Opening Device Manager through Start/search:
https://learn.microsoft.com/zh-cn/windows-hardware/drivers/install/using-device-manager

Disconnect/reconnect to identify the port:
https://docs.espressif.com/projects/esp-idf/zh_CN/latest/esp32s3/get-started/establish-serial-connection.html#check-port-on-windows

## Waiting state semantics

CSS rotation is enabled only while an automatic operation has no measurable
byte progress. Selecting a device requires user action and has no waiting cue.
At the download/write total, the bar disappears and the waiting cue starts
in the same state render. COMPLETE requires independent verification plus a
closed connection in both the installer and the UI. Failed, cancelled and
unexpected exits stop animation. Existing communication timeouts are unchanged.

Old-version Mac user report, current UI regression, and Windows hardware status
are separate records. Windows acceptance remains pending.

## Startup illustration approved instead of a photograph

On 2026-12-10 the user requested a line-art illustration based on the available
fonts/layout, replacing the earlier request for a real running photograph.
`power-on-screen.svg` is clearly labelled as a schematic. It follows the current
product's portrait geometry and footer strings in
`integration/product/platform/editor_geometry.hpp` and `editor_hud.hpp`.
It uses system Chinese fonts for legibility, without implying a pixel-identical
captured frame. The example document name and status are illustrative. It is not
Mac or Windows acceptance evidence; no hardware or firmware is changed to make it.
