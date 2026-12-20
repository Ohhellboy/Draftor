// SPDX-License-Identifier: Apache-2.0
import {TRIAL} from './trial-pin.js';
import {assertBindings,checkedPair,DownloadFailure} from './binding.js?v=20261220-1';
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
  bar.setAttribute('aria-label',state==='WRITING'?'写入进度':messages[state]);
  msg.textContent=messages[state]+(bar.hidden?'':' '+pct+'%')+'，请保持 USB 连接。';
}
function amount({file,receivedBytes,expectedBytes},error=false){
  const mb=n=>(n/1000000).toFixed(2);
  const partial=receivedBytes>0 && receivedBytes<expectedBytes;
  const rounded=mb(receivedBytes)===mb(0)||mb(receivedBytes)===mb(expectedBytes);
  if(file!=='trial.bin'||(error&&partial&&rounded))return receivedBytes+' / '+expectedBytes+' 字节';
  return mb(receivedBytes)+' / '+mb(expectedBytes)+' MB';
}
function progress(info){
  const trial=info.file==='trial.bin', checking=info.stage==='VERIFYING';
  const stage=!trial?'正在核对版本清单':checking?'正在校验 D1 固件':'正在下载 D1';
  bar.hidden=false;
  bar.setAttribute('aria-label',stage);
  if(trial&&!checking)bar.value=info.receivedBytes/info.expectedBytes*100;
  else bar.removeAttribute('value');
  const text=stage+(trial&&!checking?'　'+amount(info):'，请保持 USB 连接。');
  if(msg.textContent!==text)msg.textContent=text;
}
function downloadError(error){
  const {file,category,httpStatus}=error.detail;
  const what=file==='trial.bin'?'D1 ':'版本清单';
  const retry=['NETWORK','IDLE_TIMEOUT','INCOMPLETE'].includes(category) ||
    (category==='HTTP_STATUS' && ([408,425,429].includes(httpStatus)||httpStatus>=500));
  const reason={
    IDLE_TIMEOUT:'下载已连续 60 秒没有进展', NETWORK:'下载时网络连接中断',
    HTTP_STATUS:'下载失败（HTTP '+httpStatus+'）', INCOMPLETE:'文件不完整',
    LENGTH:'文件长度不符', SHA256:'文件校验失败', MD5:'文件校验失败',
    RELEASE:'文件校验失败', CANCELLED:'下载已取消'
  }[category]||'下载失败';
  locked=!retry && category!=='CANCELLED';
  const next=retry?'请检查网络后重试。':locked?'请停止操作并保留错误码。':'';
  const code=error.code===category?category:error.code+' / '+category;
  msg.textContent=what+reason+'。已收到 '+amount(error.detail,true)+'，未写入。'+next+' '+code;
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
    const data=await checkedPair(mode,progress);
    checkPage();show('CHECKING');
    rom=new S3Rom(new StrictSerialTransport(port,{diagnostics:d}),d);
    await rom.connect();
    checkPage();verified=await rom.replace(mode,data,show);
  }catch(e){err=e;}
  finally{
    if(rom){show('CLOSING');try{await rom.disconnect();}catch{closeFailed=true;}}
    bar.hidden=true;
  }
  const code=err?.name==='NotFoundError'?'CANCELLED':/^[A-Z][A-Z0-9_]*$/.test(err?.code||'')?err.code:'IO';
  if(closeFailed){
    locked=true;box.className='error';
    msg.textContent='串口未能正常关闭。请停止操作，保留本页及错误码 CLOSE'+(err?' / '+code:'')+'。';
  }else if(err||!verified){
    box.className='error';
    if(rom?.flashMutationStarted){
      locked=true;msg.textContent='写入结果尚未确认。请停止操作，保留错误画面，勿从首页重装。 '+code;
    }else if(!rom && err instanceof DownloadFailure){
      downloadError(err);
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
