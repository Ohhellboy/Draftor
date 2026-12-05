import test from 'node:test';
import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { phaseProgress, errorNextStep } from '../src/one-click-ui.js';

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
  for (const s of ['复制提取码', '目录示意图（非 Windows 截图）', 'HANIME', 'WAVESHARE_R7_L1_AREV1_RES_20261112', '不用自己新建文件夹，也不用修改文件夹名称。', '已有重要文件的旧卡请保留原有内容，不要清空。']) assert(html.includes(s), s);
  assert.doesNotMatch(html, /网盘链接待补|下图圈出|aria-disabled="true"/);
  assert(html.includes('assets/tf-download-qr.png'));
});
