// SPDX-License-Identifier: Apache-2.0
import {TRIAL} from './trial-pin.js';
import {PINS} from './pins.js';
import {RELEASE} from './release.js';
import {Stop,requireSafe,md5,sha256} from './safety.js';
const D1='WAVESHARE_A3_KBD_D1_ROT180_TEST_ONLY';
const STOCK='165782a52c59f677579f92a0b35e950eed5f041df349813c37bff1e9ad5680bd';
const fields=['offset','bytes','sha256','md5','id','label'];
export function assertBindings(m=RELEASE){
  const stock=PINS.files['app.bin'];
  requireSafe(TRIAL.id==='D1' && TRIAL.label===D1 && TRIAL.offset===0x10000 &&
    Number.isSafeInteger(TRIAL.bytes) && TRIAL.bytes>0 && TRIAL.bytes<=0x400000 &&
    /^[0-9a-f]{64}$/.test(TRIAL.sha256) && TRIAL.sha256!==STOCK && /^[0-9a-f]{32}$/.test(TRIAL.md5) &&
    PINS.version==='v0.1.0-alpha.3' && PINS.board==='WAVESHARE_RLCD42' && PINS.chip==='esp32s3' &&
    PINS.flashBytes===0x1000000 && PINS.slotCapacity===0x400000 &&
    stock.offset===0x10000 && stock.bytes===4021152 && stock.sha256===STOCK,'VERSION');
  for(const [file,pin] of [['trial.bin',TRIAL],['alpha3.bin',{...stock,id:PINS.version,label:PINS.label}]]){
    requireSafe(fields.every(k=>pin[k]===RELEASE[file]?.[k] && pin[k]===m?.[file]?.[k]),'VERSION');
  }
}
export function assertLabel(data,pin){
  const label=new TextEncoder().encode(pin===TRIAL?D1:PINS.label);
  let found=false;
  for(let p=data.indexOf(label[0]);p>=0;p=data.indexOf(label[0],p+1)){
    if(data[p+label.length]===0 && label.every((v,i)=>data[p+i]===v)){found=true;break;}
  }
  requireSafe(found && data[0]===0xe9 && data[3]>>4===4 && data[12]===9 && data[13]===0,'VERSION');
}

// Stream and cancellation adapted from Draftor R14 src/firmware.js (383342d0e5df).
// A deadline on *inactivity*, never on the total transfer duration.
const DOWNLOAD_IDLE_MS = 60000;
export class DownloadFailure extends Stop {
  constructor(category, detail = {}) {
    super(['LENGTH', 'SHA256', 'MD5', 'RELEASE'].includes(category) ? 'ASSET' : category === 'CANCELLED' ? 'CANCELLED' : 'DOWNLOAD');
    this.name = 'DownloadFailure';
    this.detail = Object.freeze({ category, ...detail });
  }
}
function abortable(work, signal) {
  if (signal.aborted) return Promise.reject(new Error('download aborted'));
  return new Promise((resolve, reject) => {
    const abort = () => { signal.removeEventListener('abort', abort); reject(new Error('download aborted')); };
    signal.addEventListener('abort', abort, { once: true });
    Promise.resolve(work).then(value => { signal.removeEventListener('abort', abort); resolve(value); }, error => { signal.removeEventListener('abort', abort); reject(error); });
  });
}

const manifestPin = { bytes: 548, sha256: '5679832f06e2df202086a88c0cca979d14a1bd11d9f07f8658f799ce27bba184' };

async function readPinnedAsset(name, pin, onProgress) {
  const url = new URL('./' + name, import.meta.url);
  url.searchParams.set('v', TRIAL.sha256);
  const controller = new AbortController(), { signal } = controller;
  const cancel = () => controller.abort('CANCELLED');
  const expectedBytes = pin.bytes;
  let reader, response, buffer, receivedBytes = 0, stage = 'CONNECTING', timer, complete = false;
  const detail = () => ({ file: name, stage, httpStatus: response?.status, receivedBytes, expectedBytes });
  const failure = category => new DownloadFailure(category, detail());
  const emit = () => onProgress(detail());
  const arm = () => { clearTimeout(timer); timer = setTimeout(() => controller.abort('IDLE_TIMEOUT'), DOWNLOAD_IDLE_MS); };
  const cancelled = () => failure(signal.reason === 'IDLE_TIMEOUT' ? 'IDLE_TIMEOUT' : 'CANCELLED');
  const alive = () => { if (signal.aborted) throw cancelled(); };
  window.addEventListener('pagehide', cancel);
  try {
    emit(); arm();
    response = await abortable(fetch(url, { redirect: 'error', credentials: 'omit', cache: 'no-store', signal }), signal);
    alive();
    if (!response.ok || response.redirected) throw failure('HTTP_STATUS');
    if (!response.body) throw failure('INCOMPLETE');
    // A compressed Content-Length is not the number of decoded bytes.
    const encoding = response.headers.get('content-encoding'), length = response.headers.get('content-length');
    if ((!encoding || encoding === 'identity') && length !== null && Number(length) !== expectedBytes) {
      throw failure(Number(length) < expectedBytes ? 'INCOMPLETE' : 'LENGTH');
    }
    reader = response.body.getReader();
    buffer = new Uint8Array(expectedBytes);
    stage = 'RECEIVING';
    while (true) {
      const { value, done } = await abortable(reader.read(), signal);
      alive();
      if (done) break;
      if (!(value instanceof Uint8Array)) throw failure('INCOMPLETE');
      if (!value.byteLength) continue;
      if (receivedBytes + value.byteLength > expectedBytes) throw failure('LENGTH');
      buffer.set(value, receivedBytes);
      receivedBytes += value.byteLength;
      arm(); emit();
    }
    clearTimeout(timer);
    if (receivedBytes !== expectedBytes) throw failure('INCOMPLETE');
    stage = 'VERIFYING'; emit();
    if (pin === manifestPin) {
      let manifest;
      try { manifest = JSON.parse(new TextDecoder().decode(buffer)); }
      catch { throw failure('RELEASE'); }
      assertBindings(manifest);
    }
    if (await sha256(buffer) !== pin.sha256) throw failure('SHA256');
    alive();
    if (pin === TRIAL) {
      if (md5(buffer) !== pin.md5) throw failure('MD5');
      assertLabel(buffer, TRIAL);
    }
    complete = true;
    return buffer;
  } catch (error) {
    if (signal.aborted) throw cancelled();
    if (error instanceof Stop) throw error;
    throw failure(stage === 'VERIFYING' ? 'RELEASE' : 'NETWORK');
  } finally {
    clearTimeout(timer);
    window.removeEventListener('pagehide', cancel);
    if (!complete) {
      buffer?.fill(0);
      controller.abort(signal.reason || 'FAILED');
      // A broken stream may never acknowledge cancellation.
      try { Promise.resolve(reader ? reader.cancel() : response?.body?.cancel()).catch(() => {}); } catch {}
    }
    try { reader?.releaseLock(); } catch {}
  }
}

// Bind both versions before opening the port. R14 restore owns the stock download.
export async function checkedPair(mode, onProgress = () => {}) {
  requireSafe(mode === 'trial', 'MODE');
  assertBindings();
  await readPinnedAsset('source/TEST_ONLY.json', manifestPin, onProgress);
  return readPinnedAsset('trial.bin', TRIAL, onProgress);
}
