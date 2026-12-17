// SPDX-License-Identifier: Apache-2.0
import {TRIAL} from './trial-pin.js';
import {assertBindings,checkedPair} from './binding.js';
import {requireSafe} from './safety.js';
import {S3Rom} from './rom.js';
import {StrictSerialTransport} from './serial.js';
import {Diagnostics,requestSerialPort} from './diagnostics.js';
const q=s=>document.querySelector(s);
const msg=q('#message'),box=q('#result'),bar=q('progress'),go=q('#go'),back=q('#back');
const active=window.isSecureContext && !!navigator.serial && window.top===window.self && !!crypto.subtle;
let busy=false,locked=false;
function checkPage(){
  assertBindings();
  requireSafe(TRIAL.id==='D1' && document.documentElement.dataset.trial==='D1' &&
    q('#tag').textContent==='D1' && go.textContent==='安装 D1 试验版' && back.textContent==='恢复 Alpha 3 正式版','VERSION');
}
function toggle(on){busy=on;go.disabled=back.disabled=busy||locked||!active;}
function refuse(){locked=true;box.className='error';msg.textContent='页面与 D1 版本不符，已禁用写入。请保留错误码 VERSION。';}
msg.textContent=active?'准备好后选择设备串口。完成前请保持 USB 连接。':'请在电脑上用 Chrome 或 Edge 直接打开 HTTPS 测试链接。';
try{checkPage();}catch{refuse();}
toggle(false);
const messages={CHECKING:'正在检查设备和当前版本',ERASING:'正在准备应用分区',WRITING:'正在写入应用',VERIFYING:'正在核对写入结果及其他分区',CLOSING:'正在关闭串口'};
function show(state,x=0){
  const pct=Math.min(99,Math.floor(x*100));
  bar.hidden=state!=='WRITING';bar.value=pct;
  msg.textContent=messages[state]+(bar.hidden?'':' '+pct+'%')+'，请保持 USB 连接。';
}
const known={SLOT:'当前使用其他应用分区。',OTA:'无法确认活动分区。',BOOTLOADER:'启动程序不匹配。',PARTITIONS:'分区表不匹配。',ALREADY:'设备已安装目标版本。',UNRECOGNIZED:'当前固件无法识别，请停止操作并保留错误码。',ASSET:'固件文件校验失败。',VERSION:'版本或清单不符。',DOWNLOAD:'固件下载失败。',CONNECTION:'无法打开设备，请检查数据线和下载模式。',TIMEOUT:'设备没有及时回应。',STALE:'设备或固件发生了变化。',SECURITY:'设备安全配置不支持本试验。'};
async function run(mode){
  if(busy||locked||!active)return;
  toggle(true);box.className='';bar.hidden=true;
  let rom,err,closeFailed=false,verified=false;
  try{
    checkPage();
    const d=new Diagnostics({build:'kbd-D1',mode});
    msg.textContent='请选择微雪设备的串口。';
    const port=await requestSerialPort(navigator.serial,d);
    msg.textContent='正在下载并核对 D1 和 Alpha 3，请保持 USB 连接。';
    const data=await checkedPair(mode);
    checkPage();show('CHECKING');
    rom=new S3Rom(new StrictSerialTransport(port,{diagnostics:d}),d);
    await rom.connect();
    checkPage();verified=await rom.replace(mode,data,show);
  }catch(e){err=e;}
  finally{
    if(rom){show('CLOSING');try{await rom.disconnect();}catch{closeFailed=true;}}
    bar.hidden=true;
  }
  const code=err?.name==='NotFoundError'?'CANCELLED':/^[A-Z0-9_]+$/.test(err?.code||'')?err.code:'IO';
  if(closeFailed){
    locked=true;box.className='error';
    msg.textContent='串口未能正常关闭。请停止操作，保留本页及错误码 CLOSE'+(err?' / '+code:'')+'。';
  }else if(err||!verified){
    box.className='error';
    if(rom?.flashMutationStarted){
      locked=true;msg.textContent='写入结果尚未确认。请停止操作，保留错误画面，勿从首页重装。 '+code;
    }else{
      locked=code==='VERSION';
      msg.textContent=code==='CANCELLED'?'已取消，未写入。':(known[code]||'操作已停止。')+'未写入。 '+code;
    }
  }else{
    box.className='done';msg.textContent=(mode==='trial'?'D1 试验版安装完成':'已恢复 Alpha 3 正式版')+'，校验通过，串口已关闭。可以拔掉 USB 线，正常开机。';
  }
  toggle(false);box.focus();
}
go.onclick=()=>run('trial');
// Only navigate. The tested R14 return page owns the separate USB request.
back.onclick=()=>{
  if(busy||locked||!active||back.disabled)return;
  window.location.assign(new URL('./restore/', import.meta.url));
};
window.addEventListener('beforeunload',e=>{if(busy){e.preventDefault();e.returnValue=true;}});
