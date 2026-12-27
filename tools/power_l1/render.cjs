// Read native physical ST7305 bytes and compare independently with the Host
// painter's PGM. Contact-sheet labels never enter an editor screenshot.
const fs = require('node:fs'), path = require('node:path'), assert = require('node:assert/strict');
const sharp = require('sharp');
const [dir, out, original] = process.argv.slice(2);
const w=300, h=400, x=272, y=6, iw=21, ih=11;
const raw = {width:w,height:h,channels:1};
const frames = {};
const pixel = (p,i,j)=>p[j*w+i]===0;
const inIcon = (i,j)=>i>=x && i<x+iw && j>=y && j<y+ih;
const read = (d,file)=>fs.readFileSync(path.join(d,file));
function decode(name){
 const buf=read(dir,name+'.st7305');
 assert.equal(buf.length,15000);
 const p=Buffer.alloc(w*h);
 for(let j=0;j<h;j++)for(let i=0;i<w;i++){
  const u=w-1-i,v=h-1-j;
  p[j*w+i]=((buf[(v>>1)*75+(u>>2)]>>(7-2*(u&3)-(v&1)))&1)*255;
 }
 const header=Buffer.from('P5\n300 400\n255\n');
 assert.ok(read(dir,name+'.pgm').equals(Buffer.concat([header,Buffer.from(p).reverse()])));
 if(original && /^[HV]-off$/.test(name))assert.ok(read(original,name+'.st7305').equals(buf));
 fs.writeFileSync(path.join(out,'native',name+'.st7305'),buf);
 frames[name]=p;
 return sharp(p,{raw}).greyscale().png().toFile(path.join(out,name+'.png'));
}
function check(side){
 const base=frames[side+'-0'], off=frames[side+'-off'];
 const box=[];
 for(let n=0;n<=4;n++){
  const p=frames[side+'-'+n];let ink=0,right=0;
  for(let j=0;j<h;j++)for(let i=0;i<w;i++){
   if(!inIcon(i,j))assert.equal(p[j*w+i],base[j*w+i]);
   else if(pixel(p,i,j))ink++;
   if(j<20&&i<x&&pixel(p,i,j))right=Math.max(i,right);
  }
  assert(p.subarray(20*w).equals(off.subarray(20*w)));
  assert(right<268);
  for(let i=0;i<19;i++)assert(pixel(p,x+i,y)&&pixel(p,x+i,y+10));
  for(let j=0;j<ih;j++)assert(pixel(p,x,y+j)&&pixel(p,x+18,y+j));
  for(let i=0;i<4;i++)if(n)for(let j=2;j<=8;j++)for(let k=0;k<3;k++)
   assert.equal(pixel(p,x+2+i*4+k,y+j),i<n);
  if(!n)assert(pixel(p,x+9,y+8)&&!pixel(p,x+9,y+7));
  if(side==='V')for(let j=y;j<y+ih;j++)
   assert(p.subarray(j*w+x,j*w+x+iw).equals(frames['H-'+n].subarray(j*w+x,j*w+x+iw)));
  box.push(ink);
  if(n===0)console.log(side,'last title pixel',right,'blank columns before icon',x-right-1);
 }
 assert.equal(new Set(box).size,5);
 const ime=frames[side+'-ime'];
 assert(ime.subarray(20*w).equals(frames[side+'-ime-off'].subarray(20*w)));
 assert(ime.subarray(0,20*w).equals(frames[side+'-4'].subarray(0,20*w)));
 console.log('PASS',side,'five fixed glyphs, ink counts',box.join('/'),'; no changes outside glyph between levels; y>=20 matches OFF, including IME');
}
async function render(){
 fs.mkdirSync(path.join(out,'native'),{recursive:true});
 for(const side of ['H','V']){
  for(const kind of ['off',0,1,2,3,4,'ime-off','ime'])await decode(side+'-'+kind);
  check(side);
 }
 console.log('PASS 16 native 15,000-byte frames vs PGM; 180-degree logical view; pre-layout baseline compared:',!!original);
 const W=1680,H=1108,layers=[];
 let html='<svg width="'+W+'" height="'+H+'" xmlns="http://www.w3.org/2000/svg"><rect width="100%" height="100%" fill="#eef2f1"/>';
 function label(t,a,b,s,c='#173936',weight=500){
  return '<text x="'+a+'" y="'+b+'" font-family="PingFang SC, sans-serif" font-weight="'+weight+'" font-size="'+s+'" fill="'+c+'">'+t+'</text>';
 }
 html+=label('Alpha 3.1    /    电源 L1',42,53,30,'#132c2c',650)+label('微雪 4.2 英寸     /     长标题与四档电量',437,52,22);
 html+=label('主机注入    ·    300 × 400 px    ·    ROT180',1216,51,18,'#47615e');
 for(let n=0;n<=4;n++){
  const left=42+n*324;
  html+='<rect x="'+left+'" y="86" width="300" height="68" rx="8" fill="#dbe6e3"/>';
  html+=label(['未知','一格','二格','三格','四格'][n],left+17,128,23,'#173936',600);
  const icon=await sharp(frames['H-'+n],{raw}).extract({left:x,top:y,width:iw,height:ih}).resize({width:iw*4,height:ih*4,kernel:'nearest'}).png().toBuffer();
  layers.push({input:icon,left:left+198,top:98});
  for(const [side,top] of [['H',199],['V',654]]){
   html+='<rect x="'+(left-1)+'" y="'+(top-1)+'" width="302" height="402" fill="#aec1bb"/>';
   html+=label(side==='H'?'横排':'竖排',left,top-13,17,'#40615a',500);
   layers.push({input:path.join(out,side+'-'+n+'.png'),left,top});
  }
 }
 html+=label('上方图标放大 4 倍。下方为输入前的原尺寸产品帧，未在实机取样。',42,1087,17,'#47615e')+'</svg>';
 await sharp(Buffer.from(html)).composite(layers).png().toFile(path.join(out,'Overview.png'));
}
render().catch(e=>{console.error(e);process.exitCode=1;});
