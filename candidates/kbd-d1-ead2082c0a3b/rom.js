// SPDX-License-Identifier: GPL-2.0-or-later
// ESP32-S3 ROM sequence adapted from esptool 5.3.1 (GPL-2.0-or-later).
// SPDX-FileCopyrightText: 2014-2025 Fredrik Ahlberg, Angus Gratton,
// Espressif Systems (Shanghai) CO LTD, other contributors as noted.
// Copyright 2026 Draftor contributors (JavaScript adaptation)
// Provenance and upstream anchors: docs/CAPABILITY_AUDIT.md.
import { PINS } from './pins.js';
import { Stop, requireSafe, u32, le32, concat, sha256, normalizeMac, md5, activeSlot, checkPartitions } from './safety.js';
import { TRIAL } from './trial-pin.js';
import { assertBindings, assertLabel } from './binding.js';
// R14 derivative, Draftor keyboard trial 2026-12-16. No install, recovery or erase-all path.
export const OP = Object.freeze({ FLASH_BEGIN: 0x02, FLASH_DATA: 0x03, SYNC: 0x08, WRITE_REG: 0x09, READ_REG: 0x0a, SPI_PARAMS: 0x0b, SPI_ATTACH: 0x0d, READ_FLASH_SLOW: 0x0e, MD5: 0x13, SECURITY: 0x14 });
export function parseSecurity(data) {
  requireSafe(data.length === 20, 'SECURITY');
  requireSafe(u32(data, 12) === 9, 'CHIP');
  const flags = u32(data), count = data[4];
  requireSafe((flags & ~0x7ff) === 0 && count <= 7, 'SECURITY');
  const encryption = (count.toString(2).split('1').length - 1) % 2 === 1;
  requireSafe((flags & 5) === 0 && !encryption, 'SECURITY');
  return { chip: 'ESP32-S3', securityKnown: true, secureBoot: false, flashEncryption: false,
    securityRule: 'ESP32S3_ROM20_ESPt531_V1', securityFlags: flags, cryptCount: count, romChipId: u32(data,12) };
}

export class S3Rom {
  kind = 'hardware';
  #wire; #fatal = false; #connected = false; #inFlight = false; #writesAllowed; #writeUsed = false;
  #diagnostics;
  #mutationStarted = false;
  get flashMutationStarted() { return this.#mutationStarted; }
  constructor(wire, diagnostics) {
    this.#wire=wire;
    this.#diagnostics=diagnostics;
    this.#writesAllowed=false;
  }
  #alive() { requireSafe(!this.#fatal, 'STATE'); }
  async #reply(op, dataBytes, timeout) {
    const packet = await this.#wire.read(timeout);
    requireSafe(packet.length === 8 + dataBytes + 4 && packet[0] === 1 && packet[1] === op && (packet[2] | packet[3] << 8) === dataBytes + 4, 'PROTOCOL');
    // esptool 5.3.1 check_command(): status, error reason, then two reserved
    // bytes. Only a nonzero status byte signals failure; the reason is only
    // meaningful on failure. Keep the exact S3 frame/length checks above.
    requireSafe(packet[8 + dataBytes] === 0, 'ROM_STATUS');
    this.#diagnostics?.command(op,'acceptedReplies');
    return { value: u32(packet, 4), data: packet.slice(8, 8 + dataBytes) };
  }
  async #command(op, payload = new Uint8Array(), { dataBytes = 0, checksum = 0, timeout = 10000, responses = 1 } = {}) {
    this.#alive(); requireSafe(!this.#inFlight, 'BUSY'); this.#inFlight = true;
    this.#diagnostics?.pending(1);
    try {
      requireSafe(Object.values(OP).includes(op) && payload.length <= 1040, 'PROTOCOL');
      const header = new Uint8Array(8); header[1] = op;
      new DataView(header.buffer).setUint16(2, payload.length, true);
      new DataView(header.buffer).setUint32(4, checksum, true);
      this.#diagnostics?.command(op,'attempted');
      if (op === OP.FLASH_BEGIN || op === OP.FLASH_DATA) { requireSafe(this.#writesAllowed,'LOCK'); this.#mutationStarted = true; }
      await this.#wire.write(concat(header, payload));
      this.#diagnostics?.command(op,'sent');
      let reply;
      for (let i = 0; i < responses; i++) {
        reply = await this.#reply(op, dataBytes, timeout);
        if (op === OP.SYNC) requireSafe(reply.value !== 0, 'STUB');
      }
      return reply;
    } catch (error) { this.#fatal = true; this.#diagnostics?.error(error); throw error instanceof Stop ? error : new Stop('IO'); }
    finally { this.#inFlight = false; this.#diagnostics?.pending(-1); }
  }
  async #readReg(address) { return (await this.#command(OP.READ_REG, le32(address))).value; }
  async #writeReg(address, value) {
    // Only these volatile S3 watchdog/SPI controller registers can be written.
    requireSafe([0x600080b0, 0x60008098, 0x600080b8, 0x600080b4, 0x60002000, 0x60002018, 0x60002020, 0x60002028, 0x60002058].includes(address), 'REGISTER');
    await this.#command(OP.WRITE_REG, le32(address, value, 0xffffffff, 0));
  }
  async #security() { return parseSecurity((await this.#command(OP.SECURITY, new Uint8Array(), { dataBytes: 20 })).data); }
  async #flashId() {
    const usr = await this.#readReg(0x60002018), usr2 = await this.#readReg(0x60002020);
    await this.#writeReg(0x60002028, 23);
    await this.#writeReg(0x60002018, 0x90000000);
    await this.#writeReg(0x60002020, 0x7000009f); // JEDEC RDID only; never WREN or erase.
    await this.#writeReg(0x60002058, 0);
    await this.#writeReg(0x60002000, 1 << 18);
    let complete = false;
    for (let poll = 0; poll < 10; poll++) {
      if ((await this.#readReg(0x60002000) & (1 << 18)) === 0) { complete = true; break; }
    }
    requireSafe(complete, 'FLASH');
    const id = await this.#readReg(0x60002058);
    await this.#writeReg(0x60002018, usr);
    await this.#writeReg(0x60002020, usr2);
    // 0x18 and 0x38 are the two 16 MiB JEDEC encodings in esptool's table.
    requireSafe((id & 0xff) !== 0 && (id & 0xff) !== 0xff && [0x18, 0x38].includes((id >>> 16) & 0xff), 'FLASH');
    return PINS.flashBytes;
  }
  async connect() {
    this.#alive(); requireSafe(!this.#connected, 'STATE');
    try {
      const usb = this.#wire.getInfo();
      requireSafe(usb.usbVendorId === 0x303a && usb.usbProductId === 0x1001, 'USB_TRANSPORT');
      await this.#wire.connect();
      await this.#command(OP.SYNC, concat(Uint8Array.of(7, 7, 0x12, 0x20), new Uint8Array(32).fill(0x55)), { responses: 8 });
      await this.#security();
      // As in esptool 5.3.1: inhibit JTAG watchdog resets, RAM registers only.
      await this.#writeReg(0x600080b0, 0x50d83aa1);
      await this.#writeReg(0x60008098, 0);
      await this.#writeReg(0x600080b0, 0);
      await this.#writeReg(0x600080b8, 0x8f1d312a);
      await this.#writeReg(0x600080b4, (await this.#readReg(0x600080b4) | 0x80000000) >>> 0);
      await this.#writeReg(0x600080b8, 0);
      await this.#command(OP.SPI_ATTACH, le32(0, 0));
      await this.#flashId();
      await this.#command(OP.SPI_PARAMS, le32(0, PINS.flashBytes, 0x10000, 0x1000, 256, 0xffff));
      this.#connected = true;
    } catch (error) { this.#fatal = true; throw error; }
  }
  async identity() {
    this.#alive(); requireSafe(this.#connected, 'STATE');
    try {
      const security = await this.#security();
      const flashBytes = await this.#flashId();
      const lo = await this.#readReg(0x60007044), hi = await this.#readReg(0x60007048);
      const mac = [hi >>> 8 & 255, hi & 255, lo >>> 24, lo >>> 16 & 255, lo >>> 8 & 255, lo & 255].map(v => v.toString(16).padStart(2, '0')).join(':');
      this.#diagnostics?.check('chip',security.chip);
      this.#diagnostics?.check('flashBytes',flashBytes);
      this.#diagnostics?.check('security',{known:security.securityKnown,secureBoot:security.secureBoot,flashEncryption:security.flashEncryption,rule:security.securityRule,flags:security.securityFlags,cryptCount:security.cryptCount,romChipId:security.romChipId});
      return { ...security, flashBytes, mac };
    } catch (error) { this.#fatal = true; throw error; }
  }
  #range(offset, size) {
    this.#alive(); requireSafe(this.#connected && Number.isSafeInteger(offset) && Number.isSafeInteger(size) && offset >= 0 && size > 0 && offset + size <= PINS.flashBytes, 'RANGE');
  }
  async readFlash(offset, size) {
    this.#range(offset, size);
    const out = new Uint8Array(size);
    for (let at = 0; at < size; at += 64) {
      const n = Math.min(64, size - at);
      const { data } = await this.#command(OP.READ_FLASH_SLOW, le32(offset + at, n), { dataBytes: 64 });
      out.set(data.slice(0, n), at);
    }
    return out;
  }
  async flashMd5(offset, size) {
    this.#range(offset, size);
    const { data } = await this.#command(OP.MD5, le32(offset, size, 0, 0), { dataBytes: 32, timeout: 120000 });
    const digest = new TextDecoder('ascii').decode(data).toLowerCase();
    try { requireSafe(/^[a-f0-9]{32}$/.test(digest), 'PROTOCOL'); }
    catch (error) { this.#fatal = true; throw error; }
    return digest;
  }
  async #snapshot() {
    const id=await this.identity();
    const table=await this.readFlash(0x8000,4096), ota=await this.readFlash(0xe000,8192);
    requireSafe(await this.flashMd5(0x8000,4096)===md5(table) && await this.flashMd5(0xe000,8192)===md5(ota),'READBACK');
    checkPartitions(table);
    requireSafe(await sha256(table.slice(0,3072))===PINS.files['partitions.bin'].sha256,'PARTITIONS');
    requireSafe(activeSlot(ota)===0,'SLOT');
    const boot=PINS.files['bootloader.bin'];
    requireSafe(await this.flashMd5(0,boot.bytes)===boot.md5,'BOOTLOADER');
    return [normalizeMac(id.mac),await sha256(table),await sha256(ota)].join(':');
  }
  async #guard(end) {
    return [await this.flashMd5(0,0x10000),await this.flashMd5(end,PINS.flashBytes-end)].join(':');
  }
  // Exactly two directed transitions. Filename, query, and UI supply no addresses or digests.
  async replace(direction, image, update) {
    this.#alive();
    requireSafe(this.#connected && !this.#writeUsed,'STATE');
    this.#writeUsed=true;
    requireSafe(direction==='trial' || direction==='stock','MODE');
    assertBindings();
    const stock=PINS.files['app.bin'];
    const [from,to]=direction==='trial'?[stock,TRIAL]:[TRIAL,stock];
    const offset=0x10000;
    const data=image.slice();
    requireSafe(to.offset===offset && data.length===to.bytes && await sha256(data)===to.sha256 && md5(data)===to.md5,'ASSET');
    assertLabel(data,to);
    const end=offset+Math.ceil(data.length/4096)*4096;
    requireSafe(end<=0x410000 && data.length>0,'CAPACITY');
    const meta=await this.#snapshot();
    const matches=async pin=>(await this.flashMd5(offset,pin.bytes))===pin.md5;
    if(await matches(to))throw new Stop('ALREADY');
    requireSafe(await matches(from),'UNRECOGNIZED');
    const outside=await this.#guard(end);
    const full=await this.flashMd5(0,PINS.flashBytes);
    requireSafe(await this.#snapshot()===meta && await this.flashMd5(0,PINS.flashBytes)===full && await matches(from),'STALE');
    this.#writesAllowed=true;
    try {
      update('WRITING',0);
      const progress=fraction=>update('WRITING',fraction);
      const onErase=()=>update('ERASING',0);
      const blocks = Math.ceil(data.length / 1024);
      onErase();
      await this.#command(OP.FLASH_BEGIN, le32(data.length, blocks, 1024, offset, 0), { timeout: 120000 });
      for (let sequence = 0; sequence < blocks; sequence++) {
        const block = new Uint8Array(1024).fill(0xff);
        block.set(data.subarray(sequence * 1024, Math.min(data.length, (sequence + 1) * 1024)));
        const checksum = block.reduce((sum, byte) => sum ^ byte, 0xef);
        await this.#command(OP.FLASH_DATA, concat(le32(1024, sequence, 0, 0), block), { checksum });
        if (sequence % 32 === 0 || sequence === blocks - 1) progress(Math.min(1, (sequence + 1) / blocks), { confirmedBytes: Math.min(data.length, (sequence + 1) * 1024), totalBytes: data.length });
      }
  
    } finally { this.#writesAllowed=false; }
    update('VERIFYING',1);
    requireSafe(await matches(to),'VERIFY');
    requireSafe(await this.#snapshot()===meta && await this.#guard(end)===outside,'PROTECTED_CHANGED');
    return true;
  }
  async disconnect(){this.#fatal=true;await this.#wire.disconnect();}
}
