import test from 'node:test';
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { phaseProgress, errorNextStep, installationView, startOneClickUI } from '../src/one-click-ui.js';
import { Diagnostics } from '../src/diagnostics.js';

for (const [stage, bytes, total] of [
  ['DOWNLOADING', 'receivedBytes', 'totalBytes'], ['WRITING', 'confirmedBytes', 'totalWriteBytes'],
]) {
  test(stage + ': actual bytes produce explicitly labelled phase progress', () => {
    const p = phaseProgress(stage, { [bytes]: 1234, [total]: 9876 });
    assert.equal(p.value, 1234); assert.equal(p.total, 9876);
    assert.equal(p.percent, Math.floor(1234 * 100 / 9876));
    assert.equal(p.complete, false); assert.match(p.label, /下载进度|写入进度/);
  });
  test(stage + ': last acknowledged/received byte never shows a full bar or 100%', () => {
    for (const n of [9875, 9876, 9877]) {
      const p = phaseProgress(stage, { [bytes]: n, [total]: 9876 });
      if (n < 9876) { assert(p.visible); assert(p.percent < 100); assert(p.value < p.total); }
      else assert.equal(p.visible, false);
    }
  });
}
test('unknown-duration phases and all failure states have no percentage', () => {
  for (const state of ['ERASING', 'CHECKING', 'RECHECKING', 'VERIFYING', 'VERIFIED_BOOT_PENDING', 'CLOSING', 'FAILED', 'CANCELLED'])
    assert.deepEqual(phaseProgress(state, { confirmedBytes: 99, totalWriteBytes: 100 }), { visible: false });
});
test('full progress requires independent verification and successful close together', () => {
  for (const independentVerification of [false, true]) for (const serialClosed of [false, true]) {
    const p = phaseProgress('COMPLETE', { independentVerification, serialClosed });
    assert.equal(p.visible, independentVerification && serialClosed);
    if (p.visible) { assert.equal(p.value, p.total); assert.equal(p.percent, 100); assert.equal(p.label, '安装完成'); }
  }
});
test('next-step text uses everyday language and never permits unplugging on failure', () => {
  for (const code of ['SERIAL_CLOSE', 'DOWNLOAD', 'CHIP', 'SECURITY', 'CONNECTION', 'VERIFY', 'IO', 'SERIAL_PERMISSION_DENIED']) {
    const text = errorNextStep(code);
    assert.match(text, /请/); assert.doesNotMatch(text, /串口|校验|MD5|SHA|可以拔/);
  }
});
test('card content includes independent direct download, copy, supplied QR and labelled diagram', async () => {
  const config = JSON.parse(await readFile('public/tf-download.json', 'utf8'));
  assert.equal(config.url, 'https://pan.baidu.com/s/1rKlCPF4qCJf15lzuXRFaZQ?pwd=dkfk');
  assert.equal(config.code, 'dkfk');
  const html = await readFile('one-click.html', 'utf8');
  for (const s of ['复制提取码', '<figcaption>目录示意图</figcaption>', 'HANIME', 'WAVESHARE_R7_L1_AREV1_RES_20261112', '不用自己新建文件夹，也不用修改文件夹名称。', '已有旧卡请提前备份再按照新卡操作', '复制完成后，打开存储卡']) assert(html.includes(s), s);
  assert.doesNotMatch(html, /网盘链接待补|下图圈出|aria-disabled="true"/);
  assert(html.includes('assets/tf-download-qr.png'));
});

test('all automatic phases without measurable bytes keep an active waiting indicator', () => {
  for (const state of ['CONNECTING', 'CHECKING_FILES', 'CHECKING', 'PLAN_READY', 'RECHECKING', 'ERASING', 'VERIFYING', 'VERIFIED_BOOT_PENDING', 'CLOSING']) {
    const v = installationView(state);
    assert(v.waiting, state); assert(!v.progress.visible);
    assert.equal(v.connectionNote, '请耐心等待，请保持 USB 线连接。');
    assert.doesNotMatch(v.status, /100%|可以拔/);
  }
});
test('received/acknowledged byte total hands straight from progress to waiting', () => {
  for (const [state, bytes, total] of [['DOWNLOADING', 'receivedBytes', 'totalBytes'], ['WRITING', 'confirmedBytes', 'totalWriteBytes']]) {
    const running = installationView(state, { [bytes]: 99, [total]: 100 });
    assert(running.progress.visible); assert(!running.waiting);
    const waiting = installationView(state, { [bytes]: 100, [total]: 100 });
    assert(waiting.waiting); assert(!waiting.progress.visible); assert.match(waiting.status, /正在检查/);
    assert(installationView(state).waiting, 'Missing totals use waiting, never a made-up percentage');
  }
});
test('chooser needs user action; terminal states stop waiting; unverified completion fails closed', () => {
  const choosing = installationView('SELECTING');
  assert(!choosing.waiting); assert(!choosing.showConnectionNote); assert.match(choosing.status, /请选择.*连接/);
  for (const state of ['FAILED', 'CANCELLED', 'COMPLETE']) {
    const v = installationView(state, { independentVerification: true, serialClosed: true });
    assert(!v.waiting);
    assert.equal(v.progress.visible, state === 'COMPLETE');
  }
  for (const detail of [{}, { independentVerification: true }, { serialClosed: true }]) {
    const v = installationView('COMPLETE', detail);
    assert.equal(v.state, 'FAILED'); assert(!v.waiting); assert(!v.progress.visible);
    assert.doesNotMatch(v.status, /100%|安装完成|可以拔/);
  }
});
test('battery warning precedes install; help links open new tabs and button numbers are consistent', async () => {
  const html = await readFile('one-click.html', 'utf8');
  assert(html.indexOf('安装前请先取下电池，安装过程中不要装电池。') < html.indexOf('id="install"'));
  assert.doesNotMatch(html, /type="checkbox"|④|⑤|⑥|PWR|BOOT|waveshare-hardware/);
  for (const name of ['windows-port', 'power-on']) assert(html.includes(`href="help/${name}.html" target="_blank"`));
  const power = await readFile('public/r14-help/power-on.html', 'utf8');
  assert(power.includes('hardware-front.svg'));
  assert.match(power, /正常开机时不需要按住 1 号键/);
  assert.match(power, /短按 2 号键开机，长按 2 号键关机/);
});

test('unexpected installer exit renders actionable failure, stops animation and enables retry', async () => {
  const names = ['navigator', 'document', 'location', 'window', 'isSecureContext'];
  const originals = new Map(names.map(n => [n, Object.getOwnPropertyDescriptor(globalThis, n)]));
  const elements = new Map();
  const element = id => {
    if (!elements.has(id)) elements.set(id, { hidden: false, disabled: false, textContent: '', dataset: {}, events: {},
      addEventListener(event, callback) { this.events[event] = callback; }, setAttribute() {}, focus() {} });
    return elements.get(id);
  };
  for (const [name, value] of Object.entries({
    navigator: { userAgent: 'Chrome desktop', platform: 'MacIntel', serial: { requestPort() {} } },
    document: { getElementById: element, baseURI: 'https://test.invalid/' },
    location: { origin: 'https://test.invalid', hash: '' }, window: { addEventListener() {} }, isSecureContext: true,
  })) Object.defineProperty(globalThis, name, { configurable: true, value });
  const snapshot = Diagnostics.prototype.snapshot;
  try {
    Diagnostics.prototype.snapshot = () => { throw Error('Unexpected diagnostics exit'); };
    startOneClickUI({ requestDriver: () => { throw new Error('Synthetic request failure'); }, build: 'test', sourceCommit: 'test', tfDownload: { code: 'dkfk' } });
    await element('install').events.click();
    assert.equal(element('status-panel').dataset.state, 'FAILED');
    assert.equal(element('waiting-indicator').hidden, true);
    assert.equal(element('progress-wrap').hidden, true);
    assert.equal(element('install').disabled, false);
    assert.match(element('error-detail').textContent, /重新打开.*安装/);
    assert.doesNotMatch(element('status').textContent, /可以拔|100%/);
  } finally {
    Diagnostics.prototype.snapshot = snapshot;
    for (const [name, descriptor] of originals) {
      if (descriptor) Object.defineProperty(globalThis, name, descriptor); else delete globalThis[name];
    }
  }
});
