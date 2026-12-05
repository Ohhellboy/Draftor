// SPDX-License-Identifier: Apache-2.0
import { startOneClickUI } from './one-click-ui.js';
import { S3Rom } from './rom.js';
import { StrictSerialTransport } from './serial.js';
import { requestSerialPort } from './diagnostics.js';
import tfDownload from '../public/tf-download.json';

startOneClickUI({ build: __R14_BUILD__, sourceCommit: __R14_SOURCE__, tfDownload,
  requestDriver: async diagnostics => {
    const port = await requestSerialPort(navigator.serial, diagnostics);
    return new S3Rom(new StrictSerialTransport(port, { diagnostics }), { candidate: true, diagnostics });
  } });
