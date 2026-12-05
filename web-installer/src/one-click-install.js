// SPDX-License-Identifier: Apache-2.0
// R14: one explicit install request; no saved-file or second-confirmation gate.
import { InstallSession } from './session.js';
import { ReleaseDownloader } from './firmware.js';
import { requireSafe } from './safety.js';
import { publicErrorCode } from './release-platform.js';
import { PINS } from './pins.js';

const downloadPins = { ...PINS.documents, ...PINS.files };
export const DOWNLOAD_BYTES = Object.values(downloadPins).reduce((sum, p) => sum + p.bytes, 0);

export async function runOneClickInstall({ requestDriver, diagnostics, base, fetcher, onState = () => {} }) {
  let driver, session, downloader, receipt, failure;
  const emit = (state, detail = {}) => onState(state, detail);
  try {
    // Must stay before the first await: requestPort consumes this click's activation.
    const selection = requestDriver(diagnostics);
    emit('SELECTING');
    driver = await selection;
    emit('DOWNLOADING', { receivedBytes: 0, totalBytes: DOWNLOAD_BYTES });
    const received = new Map();
    downloader = new ReleaseDownloader({ base, fetcher, onProgress: p => {
      if (p.file && Number.isInteger(p.receivedBytes)) received.set(p.file, p.receivedBytes);
      const receivedBytes = [...received.values()].reduce((sum, n) => sum + n, 0);
      emit(['VERIFYING', 'VERIFYING_RELEASE', 'READY'].includes(p.stage) ? 'CHECKING_FILES' : 'DOWNLOADING',
        { receivedBytes, totalBytes: DOWNLOAD_BYTES, file: p.file });
    } });
    const release = await downloader.load();
    session = new InstallSession(driver, release, { candidate: true, bindSelectedIdentity: true,
      allowCleanInstall: true, automaticInstall: true, diagnostics,
      onState: (state, r) => {
        // Content verification alone is never installation success.
        if (state !== 'STOP') emit(state, r);
      } });
    await session.prepare({});
    receipt = await session.execute();
    requireSafe(receipt.independentVerification === true && session.state === 'VERIFIED_BOOT_PENDING', 'VERIFY');
  } catch (error) {
    failure = { code: publicErrorCode(error), download: error.detail };
    diagnostics.error(error);
    receipt = session?.receipt();
  } finally {
    // Stop network work before closing any serial ownership.
    downloader?.dispose();
    if (driver) {
      emit('CLOSING');
      try {
        if (session) await session.close();
        else await driver.disconnect();
      } catch (error) {
        failure = { code: 'SERIAL_CLOSE', previousError: failure?.code };
        diagnostics.error(error);
      }
    }
  }
  const result = { ...(receipt || {}), status: failure ? 'FAILED' : 'COMPLETE',
    serialClosed: driver ? !failure || failure.code !== 'SERIAL_CLOSE' : false,
    ...(failure ? { error: failure.code, failure } : {}), diagnostics: diagnostics.snapshot() };
  if (!failure) {
    requireSafe(result.independentVerification && result.serialClosed, 'COMPLETION');
    emit('COMPLETE', result);
  } else emit(failure.code === 'PORT_SELECTION_CANCELLED' ? 'CANCELLED' : 'FAILED', result);
  return result;
}
