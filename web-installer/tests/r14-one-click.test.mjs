import test from 'node:test';
import assert from 'node:assert/strict';
import { runOneClickInstall, DOWNLOAD_BYTES } from '../src/one-click-install.js';
import { InstallSession } from '../src/session.js';
import { errorNextStep, installationView } from '../src/one-click-ui.js';
import { draftorFlash, factoryFlash, realRomFixture, inputs, release } from './r9-fixture.mjs';
import { Diagnostics } from '../src/diagnostics.js';
import { PINS } from '../src/pins.js';

const base = new URL('https://candidate.invalid/firmware/');
function fetcher(url) {
  const bytes = inputs[url.pathname.split('/').at(-1)];
  let offset = 0;
  return new Response(new ReadableStream({ pull(controller) {
    if (offset === bytes.length) return controller.close();
    const end = Math.min(bytes.length, offset + 8192);
    controller.enqueue(bytes.slice(offset, end)); offset = end;
  } }), { headers: { 'content-length': String(bytes.length) } });
}
function create(flash, options = {}) {
  const fresh = options.fresh !== false;
  const f = realRomFixture(flash, { fullRecovery: false, firstInstall: fresh, ...options }, { candidate: true });
  f.states = []; f.requests = 0;
  f.run = (overrides = {}) => runOneClickInstall({ base, fetcher, diagnostics: f.diagnostics,
    requestDriver: () => { f.requests++; return Promise.resolve(f.rom); },
    onState: (state, detail) => f.states.push({ state, ...detail, view: installationView(state, detail) }), ...overrides });
  return f;
}
const changed = () => { const flash = draftorFlash(); flash[0x11000] ^= 1; return flash; };
for (const [name, original, fresh, initial] of [
  ['factory', factoryFlash, true, 'waveshare-factory-20260120'],
  ['installed Alpha 3', draftorFlash, false, 'compatible-draftor'],
  ['unknown firmware', () => new Uint8Array(PINS.flashBytes).fill(0x5a), true, 'unrecognized'],
  ['blank', () => new Uint8Array(PINS.flashBytes).fill(255), true, 'blank'],
  ['interrupted prior install', changed, true, 'unrecognized'],
]) test('one request automatically completes: ' + name, async () => {
  const f = create(await original(), { fresh });
  const result = await f.run();
  assert.equal(result.status, 'COMPLETE');
  assert.equal(result.plan.initialState, initial);
  assert.equal(result.plan.mode, fresh ? 'fresh' : 'update');
  assert.equal(result.plan.backupPolicy, 'NOT_CAPTURED_USER_AUTHORIZED_INSTALL');
  assert.equal(result.independentVerification, true);
  assert.equal(result.serialClosed, true);
  assert.equal(f.requests, 1); assert.equal(f.port.openCount, 1); assert.equal(f.port.closeCount, 1);
  assert.equal(f.port.signalCount, 0);
  assert.equal(f.port.counts.get(2), fresh ? 5 : 1);
  assert(f.port.counts.get(14) < 2000, 'No full Flash backup capture');
  assert.equal(result.diagnostics.closeResult, 'CLOSED');
  assert.deepEqual(f.states.slice(-3).map(s => s.state), ['VERIFIED_BOOT_PENDING', 'CLOSING', 'COMPLETE']);
  assert(!f.states.some(s => /BACKUP|PROTECT|CONFIRM/.test(s.state)));
  for (const s of f.states) {
    if (s.state !== 'COMPLETE') assert.doesNotMatch(s.view.status, /100%|可以拔/);
    if (['CONNECTING', 'CHECKING_FILES', 'CHECKING', 'PLAN_READY', 'RECHECKING', 'ERASING', 'VERIFYING', 'VERIFIED_BOOT_PENDING', 'CLOSING'].includes(s.state)) assert(s.view.waiting, s.state);
    if (['DOWNLOADING', 'WRITING'].includes(s.state)) assert(s.view.progress.visible || s.view.waiting, 'No static gap during byte transitions');
  }
  assert(!f.states.at(-1).view.waiting);
  const download = f.states.filter(s => s.state === 'DOWNLOADING');
  assert(download.length > 100);
  assert.equal(Math.max(...download.map(s => s.receivedBytes)), DOWNLOAD_BYTES);
  assert(download.every((s, i) => i === 0 || s.receivedBytes >= download[i - 1].receivedBytes));
  const writes = f.states.filter(s => s.state === 'WRITING' && s.confirmedBytes !== undefined);
  const total = result.plan.writes.reduce((n, p) => n + p.bytes, 0);
  assert.equal(writes[0].confirmedBytes, 1024);
  assert.equal(writes.at(-1).confirmedBytes, total);
  assert(writes.every((s, i) => s.totalWriteBytes === total && s.progress === s.confirmedBytes / total && (!i || s.confirmedBytes > writes[i - 1].confirmedBytes)));
  if (fresh) {
    const expected = new Uint8Array(PINS.flashBytes).fill(255);
    for (const [name, pin] of Object.entries(PINS.files)) expected.set(inputs[name], pin.offset);
    assert.deepEqual(f.flash, expected);
    assert(writes.find(s => s.confirmedBytes === 19968));
    assert(writes.find(s => s.confirmedBytes === 23040));
  }
});

test('requestPort is invoked synchronously before network work', async () => {
  const events = [], diagnostics = new Diagnostics();
  const run = runOneClickInstall({ diagnostics, base, fetcher: () => { events.push('network'); },
    requestDriver: () => { events.push('picker'); throw new DOMException('cancel', 'NotFoundError'); },
    onState: s => events.push(s) });
  assert.equal(events[0], 'picker');
  const r = await run;
  assert.equal(r.error, 'PORT_SELECTION_CANCELLED');
  assert(!events.includes('network')); assert(!events.includes('COMPLETE'));
});
test('download failure closes selected ownership without opening or writing the device', async () => {
  const f = create(draftorFlash(), { fresh: false });
  const r = await f.run({ fetcher: () => { throw Error('network failure'); } });
  assert.equal(r.error, 'DOWNLOAD'); assert.equal(r.status, 'FAILED');
  assert.equal(f.port.openCount, 0); assert.equal(f.port.counts.get(2) || 0, 0);
  assert.equal(f.states.at(-1).state, 'FAILED');
});
for (const [name, options, error] of [
  ['write', { throwOn: { op: 3, nth: 5 } }, 'IO'],
  ['verification', { corruptWrite: true }, 'VERIFY'],
  ['close', { closeError: true }, 'SERIAL_CLOSE'],
  ['chip', { chipId: 2 }, 'CHIP'],
  ['capacity', { jedec: 0x1740ef }, 'FLASH'],
  ['secure boot', { securityFlags: 1 }, 'SECURITY'],
  ['encryption', { cryptCount: 1 }, 'SECURITY'],
]) test(name + ' failure cannot report completion or permission to unplug', async () => {
  const f = create(draftorFlash(), { fresh: false, ...options });
  const r = await f.run();
  assert.equal(r.status, 'FAILED'); assert.equal(r.error, error);
  assert(!f.states.some(s => s.state === 'COMPLETE'));
  assert(!errorNextStep(r.error).includes('可以拔'));
  assert.equal(f.port.closeCount, 1);
  assert(!f.states.at(-1).view.waiting, 'Failure stops waiting');
  if (name === 'close') { assert.equal(r.independentVerification, true); assert.equal(r.serialClosed, false); }
  if (['chip', 'capacity', 'secure boot', 'encryption'].includes(name)) assert.equal(f.port.counts.get(2) || 0, 0);
});
test('original fingerprint still blocks a changed device before any erase', async () => {
  const f = create(new Uint8Array(PINS.flashBytes).fill(255));
  const s = new InstallSession(f.rom, release, { candidate: true, bindSelectedIdentity: true, allowCleanInstall: true, automaticInstall: true });
  await s.prepare({}); f.flash[0x900000] = 1;
  await assert.rejects(s.execute(), { code: 'BACKUP_STALE' });
  assert.equal(f.port.counts.get(2) || 0, 0); await s.close();
});
test('final protected-region verification remains mandatory', async () => {
  const f = create(draftorFlash(), { fresh: false });
  const write = f.rom.writeImage.bind(f.rom);
  f.rom.writeImage = async (...args) => { await write(...args); f.flash[0x900000] ^= 1; };
  const r = await f.run();
  assert.equal(r.error, 'PROTECTED_CHANGED'); assert.equal(r.status, 'FAILED');
  assert(!f.states.some(s => s.state === 'COMPLETE'));
});
test('automatic flow cannot be enabled without clean-install identity binding', () => {
  assert.throws(() => new InstallSession({}, release, { automaticInstall: true }), { code: 'BUILD_SCOPE' });
});
test('successful verification cannot complete while serial close is still pending', async () => {
  const f = create(draftorFlash(), { fresh: false });
  let releaseClose, enteredClose;
  const closeEntered = new Promise(resolve => { enteredClose = resolve; });
  f.port.close = () => { f.port.closeCount++; enteredClose(); return new Promise(resolve => { releaseClose = resolve; }); };
  const pending = f.run(); await closeEntered;
  assert(f.states.some(s => s.state === 'VERIFIED_BOOT_PENDING'));
  assert.equal(f.states.at(-1).state, 'CLOSING');
  assert(f.states.at(-1).view.waiting);
  assert(!f.states.at(-1).view.progress.visible);
  assert(!f.states.some(s => s.state === 'COMPLETE'));
  releaseClose();
  assert.equal((await pending).status, 'COMPLETE');
});
