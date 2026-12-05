// SPDX-License-Identifier: Apache-2.0
import { Diagnostics } from './diagnostics.js';
import { runOneClickInstall } from './one-click-install.js';
import { browserIsQualified, platformMessage } from './release-platform.js';

const actions = {
  SELECTING: '请选择这块微雪板，再点浏览器的「连接」。',
  DOWNLOADING: '正在下载安装文件', CHECKING_FILES: '正在检查安装文件',
  CONNECTING: '正在连接设备', CHECKING: '正在检查设备',
  PLAN_READY: '已确认安装方式，正在继续', RECHECKING: '正在复核设备',
  ERASING: '正在擦除需要写入的区域', WRITING: '正在写入草稿机',
  VERIFYING: '正在检查写入结果', VERIFIED_BOOT_PENDING: '写入内容已通过检查，正在结束连接',
  CLOSING: '正在关闭串口', CANCELLED: '已取消选择设备。再次点击「安装草稿机」即可重试。',
  COMPLETE: '100%　安装完成。现在可以拔下 USB 线。',
};
export function errorNextStep(code) {
  if (code === 'SERIAL_CLOSE') return '串口未能关闭。请保持 USB 线连接，关闭本页及其他串口工具，再重新打开此页安装。';
  if (['DOWNLOAD', 'ASSET', 'IMAGE'].includes(code)) return '安装文件未能下载或检查通过。请检查网络后，再点「安装草稿机」重试。';
  if (['CHIP', 'FLASH', 'USB_TRANSPORT', 'SECURITY'].includes(code)) return '设备检查未通过。请确认连接的是微雪 ESP32-S3-RLCD-4.2（16 MB），把本页错误编号发给测试负责人后再继续。';
  if (code === 'SERIAL_PERMISSION_DENIED') return '请用 Windows 桌面 Chrome 或 Edge 打开本页，并在浏览器中允许串口连接。';
  if (['CONNECTION', 'TIMEOUT', 'PROTOCOL'].includes(code)) return '请保持 USB 线连接，关闭其他烧录页面和串口工具，再重新打开本页安装。连接窗口没有设备时，按下方帮助操作。';
  if (['BACKUP_STALE', 'STALE_PLAN', 'IDENTITY'].includes(code)) return '检查期间设备状态发生变化。请保持 USB 线连接，关闭本页，再重新打开并选择同一块板安装。';
  return '安装未完成。请保持 USB 线连接，关闭本页及其他串口工具，再重新打开本页安装；再次失败时，把错误编号发给测试负责人。';
}

export function startOneClickUI({ requestDriver, build, sourceCommit, tfDownload, fetcher }) {
  const $ = id => document.getElementById(id);
  let busy = false;
  const qualified = browserIsQualified();
  if (!qualified) { $('environment').textContent = platformMessage('zh'); $('install').disabled = true; }
  if (tfDownload.url) {
    const url = new URL(tfDownload.url);
    if (url.protocol !== 'https:' || url.hostname !== 'pan.baidu.com') throw Error('TF link must be a Baidu HTTPS share');
    $('tf-download').href = url.href; $('tf-download').removeAttribute('aria-disabled');
    $('tf-pending').hidden = true;
    $('tf-code').textContent = tfDownload.code ? '提取码：' + tfDownload.code : '';
  }
  $('version').textContent = build + ' · Windows 实板验收待记录';
  $('empty-list').addEventListener('click', () => {
    $('device-help').hidden = false;
    $('board-photo').src = $('board-photo').dataset.src;
    $('empty-list').hidden = true;
  });
  $('install').addEventListener('click', async () => {
    if (busy || !qualified) return;
    busy = true; $('install').disabled = true;
    $('device-help').hidden = true; $('empty-list').hidden = true;
    $('status-panel').hidden = false;
    const diagnostics = new Diagnostics({ build, sourceCommit, originType: 'https-candidate',
      origin: location.origin, mode: 'one-click-install', simulation: false });
    try {
      await runOneClickInstall({ requestDriver, diagnostics, fetcher,
        base: new URL('firmware/', document.baseURI), onState: (state, detail) => {
          $('status-panel').dataset.state = state;
          $('status').textContent = actions[state] || '安装未完成';
          $('keep-connected').hidden = ['SELECTING', 'CANCELLED', 'COMPLETE'].includes(state);
          $('error-detail').textContent = '';
          const downloading = state === 'DOWNLOADING';
          const writing = state === 'WRITING' && Number.isInteger(detail.confirmedBytes);
          $('progress-wrap').hidden = !(downloading || writing);
          if (downloading || writing) {
            const bytes = writing ? detail.confirmedBytes : detail.receivedBytes;
            const total = writing ? detail.totalWriteBytes : detail.totalBytes;
            $('progress').max = total; $('progress').value = bytes;
            $('progress').setAttribute('aria-label', downloading ? '下载进度' : '写入进度');
            $('progress-value').textContent = `${Math.floor(bytes * 100 / total)}%`;
            $('byte-count').textContent = `${bytes.toLocaleString('zh-CN')} / ${total.toLocaleString('zh-CN')} 字节`;
          }
          if (state === 'FAILED') {
            $('status').textContent = '安装未完成';
            $('error-detail').textContent = errorNextStep(detail.error) + '（' + detail.error + '）';
            $('empty-list').hidden = !['CONNECTION', 'TIMEOUT', 'PROTOCOL'].includes(detail.error);
          }
          if (state === 'CANCELLED') $('empty-list').hidden = false;
          if (state === 'COMPLETE') $('install').hidden = true;
        } });
    } finally { busy = false; $('install').disabled = !qualified; }
  });
}
