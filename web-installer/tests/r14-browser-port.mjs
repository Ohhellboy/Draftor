// TEST ONLY. Loaded before the unchanged production app; cannot access native USB.
import { RomDevicePort } from './rom-device.mjs';
import app from '../public/firmware/app.bin';
import boot from '../public/firmware/bootloader.bin';
import table from '../public/firmware/partitions.bin';
import ota from '../public/firmware/boot_app0.bin';
import factory from '../release-inputs/factory/ESP32-S3-RLCD-4.2_FactoryOnly_20260120.bin';
const query = new URL(location.href).searchParams;
const scenario = query.get('scenario') || 'factory', fault = query.get('fault') || '';
const flash = new Uint8Array(16777216).fill(255);
if (scenario === 'factory') flash.set(factory);
else if (['update', 'interrupted'].includes(scenario)) {
  flash.set(boot); flash.set(table, 32768); flash.set(ota, 57344); flash.set(app, 65536);
  if (scenario === 'interrupted') flash[0x11000] ^= 1;
} else if (scenario === 'unknown') flash.fill(0x5a);
else if (scenario !== 'blank') throw Error('Unknown test scenario');
const options = { reservedFF: true, emptySlip: true, firstInstall: scenario !== 'update', fullRecovery: false, yieldEvery: 32 };
if (fault === 'write') options.throwOn = { op: 3, nth: 5 };
if (fault === 'verify') options.corruptWrite = true;
if (fault === 'close') options.closeError = true;
if (fault === 'connection') options.openError = true;
const port = new RomDevicePort(flash, options);
const record = { synthetic: true, nativeUsbAvailable: false, requests: 0, userGesture: false, states: [], scenario, fault };
const holdStates = new Set((query.get('hold') || '').split(','));
let releaseGate, wireWriter;
async function pauseAt(state) {
  if (!holdStates.delete(state)) return;
  record.heldAt = state;
  await new Promise(resolve => { releaseGate = resolve; });
  record.heldAt = null;
}
const originalOpen = port.open.bind(port), originalClose = port.close.bind(port);
port.open = async options => {
  await pauseAt('CONNECTING');
  await originalOpen(options);
  wireWriter = port.writable.getWriter();
  port.writable = new WritableStream({
    async write(bytes) {
      await pauseAt(document.querySelector('#status-panel').dataset.state);
      return wireWriter.write(bytes);
    },
  });
};
port.close = async () => {
  await pauseAt('CLOSING');
  wireWriter?.releaseLock();
  return originalClose();
};
window.__r14Test = { record, port, release: () => releaseGate?.() };
Object.defineProperty(navigator, 'serial', { configurable: false, value: {
  requestPort: async ({ filters }) => {
    record.requests++; record.userGesture = navigator.userActivation.isActive;
    if (filters[0].usbVendorId !== 0x303a || filters[0].usbProductId !== 0x1001) throw Error('Filter mismatch');
    await pauseAt('SELECTING');
    if (fault === 'cancel') throw new DOMException('Synthetic cancellation', 'NotFoundError');
    return port;
  }, getPorts: async () => [],
} });
document.addEventListener('DOMContentLoaded', () => {
  const banner = document.createElement('div');
  banner.textContent = '软件流程测试 · 使用独立模拟串口 · 非 Windows 实板结果';
  banner.setAttribute('style', 'padding:8px;text-align:center;background:#fff0bf;color:#542e00;font:14px system-ui');
  document.body.prepend(banner);
  new MutationObserver(() => {
    const state = document.querySelector('#status-panel').dataset.state;
    const waiting = !document.querySelector('#waiting-indicator').hidden;
    const progressHidden = document.querySelector('#progress-wrap').hidden;
    const previous = record.states.at(-1);
    if (previous?.state !== state || previous?.waiting !== waiting || previous?.progressHidden !== progressHidden) record.states.push({ state, waiting,
      connectionNote: document.querySelector('#keep-connected').hidden ? '' : document.querySelector('#keep-connected').textContent,
      progressHidden: document.querySelector('#progress-wrap').hidden,
      text: document.querySelector('#status').textContent,
      progressValue: document.querySelector('#progress').value,
      progressMax: document.querySelector('#progress').max,
      progressText: document.querySelector('#progress-value').textContent,
      closed: port.closeCount, flashData: port.counts.get(3) || 0 });
  }).observe(document.querySelector('#status-panel'), { attributes: true, subtree: true, childList: true, characterData: true });
}, { once: true });
