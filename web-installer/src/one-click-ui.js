// SPDX-License-Identifier: Apache-2.0
import { Diagnostics } from './diagnostics.js';
import { runOneClickInstall } from './one-click-install.js';
import { browserIsQualified, publicErrorCode } from './release-platform.js';

const actions = {
  SELECTING: '请选择这块微雪板，再点浏览器的「连接」。',
  DOWNLOADING: '正在下载安装文件', CHECKING_FILES: '正在检查安装文件',
  CONNECTING: '正在连接设备', CHECKING: '正在检查设备',
  PLAN_READY: '正在准备安装', RECHECKING: '正在检查设备',
  ERASING: '正在清除旧系统', WRITING: '正在写入草稿机',
  VERIFYING: '正在检查安装结果', VERIFIED_BOOT_PENDING: '检查通过，正在结束安装',
  CLOSING: '正在结束安装', CANCELLED: '已取消选择设备。再次点击「安装草稿机」即可重试。',
  COMPLETE: '100%　安装完成。现在可以拔下 USB 线。',
};
export function errorNextStep(code) {
  if (code === 'SERIAL_CLOSE') return '安装还没有正常结束。请保持 USB 线连接，关闭本页和其他正在连接这块板的程序，再重新打开此页安装。';
  if (['DOWNLOAD', 'ASSET', 'IMAGE'].includes(code)) return '安装文件未能下载或检查通过。请检查网络后，再点「安装草稿机」重试。';
  if (['CHIP', 'FLASH', 'USB_TRANSPORT', 'SECURITY'].includes(code)) return '设备检查未通过。请核对板上的型号是否为微雪 ESP32-S3-RLCD-4.2（16 MB），并把本页截图发给测试负责人。';
  if (code === 'SERIAL_PERMISSION_DENIED') return '请在电脑上用 Chrome 或 Edge 打开本页，并在浏览器弹出的窗口中允许连接设备。';
  if (['CONNECTION', 'TIMEOUT', 'PROTOCOL'].includes(code)) return '请保持 USB 线连接，关闭其他安装页面和正在连接这块板的程序，再重新打开本页安装。连接窗口没有设备时，按下方帮助操作。';
  if (['BACKUP_STALE', 'STALE_PLAN', 'IDENTITY'].includes(code)) return '检查期间设备状态发生变化。请保持 USB 线连接，关闭本页，再重新打开并选择同一块板安装。';
  return '请保持 USB 线连接，关闭本页和其他正在连接这块板的程序，再重新打开本页安装；再次失败时，把本页截图发给测试负责人。';
}

// A phase reaching its byte total transitions to a text-only check. A full bar
// and 100% are reserved for verified installation AND a closed connection.
export function phaseProgress(state, detail = {}) {
  if (state === 'COMPLETE' && detail.independentVerification === true && detail.serialClosed === true)
    return { visible: true, complete: true, value: 1, total: 1, label: '安装完成', percent: 100 };
  const downloading = state === 'DOWNLOADING', writing = state === 'WRITING';
  const value = downloading ? detail.receivedBytes : detail.confirmedBytes;
  const total = downloading ? detail.totalBytes : detail.totalWriteBytes;
  if ((!downloading && !writing) || !Number.isSafeInteger(value) || !Number.isSafeInteger(total) || value < 0 || total <= 0 || value >= total)
    return { visible: false };
  return { visible: true, complete: false, value, total,
    label: downloading ? '下载进度' : '写入进度', percent: Math.floor(value * 100 / total) };
}

const automaticStates = new Set(['DOWNLOADING', 'CHECKING_FILES', 'CONNECTING', 'CHECKING',
  'PLAN_READY', 'RECHECKING', 'ERASING', 'WRITING', 'VERIFYING', 'VERIFIED_BOOT_PENDING', 'CLOSING']);

// The indicator describes an outstanding operation, never elapsed time or progress.
export function installationView(state, detail = {}) {
  const progress = phaseProgress(state, detail);
  if (state === 'COMPLETE' && !progress.complete) return installationView('FAILED', { error: 'COMPLETION' });
  let status = actions[state] || '安装未完成';
  if (state === 'WRITING' && detail.confirmedBytes >= detail.totalWriteBytes && detail.totalWriteBytes > 0)
    status = '写入完成，正在检查安装结果';
  if (state === 'DOWNLOADING' && detail.receivedBytes >= detail.totalBytes && detail.totalBytes > 0)
    status = '下载完成，正在检查安装文件';
  const waiting = automaticStates.has(state) && !progress.visible;
  return { state, status, progress, waiting, error: detail.error,
    connectionNote: waiting ? '请耐心等待，请保持 USB 线连接。' : '请保持 USB 线连接',
    showConnectionNote: !['SELECTING', 'CANCELLED', 'COMPLETE'].includes(state) };
}

export function startOneClickUI({ requestDriver, build, sourceCommit, tfDownload, fetcher }) {
  const $ = id => document.getElementById(id);
  let busy = false;
  const qualified = browserIsQualified();
  if (!qualified) { $('environment').textContent = '请在电脑上用 Chrome 或 Edge 打开本页安装。存储卡资料仍可直接下载。'; $('install').disabled = true; }
  // Card download and clipboard access never gate or request access to the board.
  $('copy-code').addEventListener('click', async () => {
    try {
      await navigator.clipboard.writeText(tfDownload.code);
      $('copy-result').textContent = '已复制';
    } catch {
      $('copy-result').textContent = '请选中旁边的提取码，按 Ctrl+C 复制（Mac 按 ⌘C）。';
    }
  });
  $('version').textContent = '微雪 Alpha 3 · 安装测试版';
  $('version').dataset.build = build;
  const showDeviceHelp = () => {
    $('device-help').hidden = false;
    $('board-diagram').src = $('board-diagram').dataset.src;
    $('empty-list').hidden = true;
    $('device-help').focus();
  };
  $('empty-list').addEventListener('click', showDeviceHelp);
  if (location.hash === '#device-help') showDeviceHelp();
  window.addEventListener('hashchange', () => {
    if (location.hash === '#device-help' && !busy) showDeviceHelp();
  });
  $('install').addEventListener('click', async () => {
    if (busy || !qualified) return;
    busy = true; $('install').disabled = true;
    $('device-help').hidden = true; $('empty-list').hidden = true;
    $('status-panel').hidden = false;
    const diagnostics = new Diagnostics({ build, sourceCommit, originType: 'https-candidate',
      origin: location.origin, mode: 'one-click-install', simulation: false });
    const render = (state, detail = {}) => {
      const view = installationView(state, detail);
      state = view.state;
      $('status-panel').dataset.state = state;
      $('status').textContent = view.status;
      $('waiting-indicator').hidden = !view.waiting;
      $('keep-connected').hidden = !view.showConnectionNote;
      $('keep-connected').textContent = view.connectionNote;
      $('success-help').hidden = state !== 'COMPLETE';
      $('error-detail').textContent = '';
      $('diagnostic-info').hidden = true;
      const progress = view.progress;
      $('progress-wrap').hidden = !progress.visible;
      if (progress.visible) {
        $('progress').max = progress.total; $('progress').value = progress.value;
        $('progress').setAttribute('aria-label', progress.label);
        $('progress-label').hidden = progress.complete;
        $('progress-value').textContent = progress.complete ? '' : `${progress.label} ${progress.percent}%`;
        $('byte-count').textContent = progress.complete ? '' : `${progress.value.toLocaleString('zh-CN')} / ${progress.total.toLocaleString('zh-CN')} 字节`;
      }
      if (state === 'FAILED') {
        $('error-detail').textContent = errorNextStep(view.error);
        $('diagnostic-info').hidden = false;
        $('error-code').textContent = '错误编号：' + view.error;
        $('empty-list').hidden = !['CONNECTION', 'TIMEOUT', 'PROTOCOL'].includes(view.error);
      }
      if (state === 'CANCELLED') $('empty-list').hidden = false;
      if (state === 'COMPLETE') $('install').hidden = true;
    };
    try {
      await runOneClickInstall({ requestDriver, diagnostics, fetcher,
        base: new URL('firmware/', document.baseURI), onState: render });
    } catch (error) {
      render('FAILED', { error: publicErrorCode(error) });
    } finally {
      $('waiting-indicator').hidden = true;
      busy = false; $('install').disabled = !qualified;
    }
  });
}
