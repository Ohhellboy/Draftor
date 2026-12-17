// SPDX-License-Identifier: Apache-2.0
import {TRIAL} from './trial-pin.js';
import {PINS} from './pins.js';
import {RELEASE} from './release.js';
import {requireSafe,md5,sha256} from './safety.js';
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
async function download(file,hash){
  const url=new URL('./'+file,import.meta.url);
  url.searchParams.set('v',hash);
  const result=await fetch(url,{cache:'no-store',redirect:'error',credentials:'omit',signal:AbortSignal.timeout(120000)});
  requireSafe(result.ok,'DOWNLOAD');
  return result;
}
// Authenticate both directions before the serial transport is opened.
export async function checkedPair(mode){
  requireSafe(mode==='trial'||mode==='stock','MODE');
  assertBindings();
  assertBindings(await (await download('source/TEST_ONLY.json',TRIAL.sha256)).json());
  const load=async (file,pin)=>{
    const bytes=new Uint8Array(await (await download(file,pin.sha256)).arrayBuffer());
    requireSafe(bytes.length===pin.bytes && await sha256(bytes)===pin.sha256 && md5(bytes)===pin.md5,'ASSET');
    assertLabel(bytes,pin);
    return bytes;
  };
  const [trial,stock]=await Promise.all([load('trial.bin',TRIAL),load('alpha3.bin',PINS.files['app.bin'])]);
  return mode==='trial'?trial:stock;
}
