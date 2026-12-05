import { chromium } from '@playwright/test';
import assert from 'node:assert/strict';
import { mkdir, writeFile } from 'node:fs/promises';
const [base = 'http://127.0.0.1:4174/', out = 'evidence/r14-browser'] = process.argv.slice(2);
await mkdir(out, { recursive: true });
const browser = await chromium.launch({ channel: 'chrome', headless: true });
const results = [];
try {
  for (const [scenario, fault] of [
    ['factory', ''], ['update', ''], ['unknown', ''], ['blank', ''], ['interrupted', ''],
    ['factory', 'cancel'], ['factory', 'download'], ['factory', 'write'], ['factory', 'verify'], ['update', 'close'],
  ]) {
    const context = await browser.newContext({ viewport: { width: 1280, height: 1000 } });
    const page = await context.newPage(), errors = [], dialogs = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('dialog', async d => { dialogs.push(d.type()); await d.dismiss(); });
    if (fault === 'download') await page.route('**/firmware/app.bin', r => r.fulfill({ status: 503, body: 'Synthetic download failure' }));
    await page.goto(base + '?scenario=' + scenario + '&fault=' + fault);
    await page.waitForFunction(() => !!window.__r14Test);
    assert.equal(await page.locator('#device-help').isVisible(), false);
    if (scenario === 'factory' && !fault) await page.screenshot({ path: out + '/01-before.png', fullPage: true });
    await page.locator('#install').click();
    if (scenario === 'factory' && !fault) {
      await page.waitForFunction(() => document.querySelector('#status-panel').dataset.state === 'WRITING' && !document.querySelector('#progress-wrap').hidden);
      await page.screenshot({ path: out + '/02-installing.png', fullPage: true });
      // A duplicate click while active must not open a second device picker.
      await page.evaluate(() => document.querySelector('#install').click());
    }
    const terminal = fault === 'cancel' ? 'CANCELLED' : fault ? 'FAILED' : 'COMPLETE';
    await page.waitForFunction(s => document.querySelector('#status-panel').dataset.state === s, terminal, { timeout: 120000 });
    const record = await page.evaluate(() => ({ ...window.__r14Test.record,
      opens: window.__r14Test.port.openCount, closes: window.__r14Test.port.closeCount,
      begins: window.__r14Test.port.counts.get(2) || 0, data: window.__r14Test.port.counts.get(3) || 0,
      resets: window.__r14Test.port.signalCount,
      status: document.querySelector('#status').textContent,
      progressHidden: document.querySelector('#progress-wrap').hidden,
      helpHidden: document.querySelector('#device-help').hidden,
      bodyText: document.body.innerText }));
    assert.equal(record.requests, 1); assert.equal(record.userGesture, true); assert.equal(record.resets, 0);
    assert.equal(record.progressHidden, true);
    assert.equal(record.helpHidden, true, 'Cancel does not automatically show empty-list photo');
    assert.equal(dialogs.length, 0, 'No secondary confirmation dialog');
    assert.deepEqual(errors, []);
    for (const state of record.states.filter(s => ['ERASING', 'VERIFYING', 'CLOSING'].includes(s.state))) assert(state.progressHidden);
    if (!fault) {
      assert.equal(record.closes, 1);
      assert.equal(record.status, '100%　安装完成。现在可以拔下 USB 线。');
      if (scenario === 'factory') await page.screenshot({ path: out + '/03-success.png', fullPage: true });
    } else {
      assert(!record.bodyText.includes('可以拔下'));
      if (fault === 'write') await page.screenshot({ path: out + '/04-failure.png', fullPage: true });
      if (fault === 'close') await page.screenshot({ path: out + '/05-close-failure.png', fullPage: true });
      if (['cancel', 'download'].includes(fault)) assert.equal(record.begins, 0);
      if (fault === 'cancel') {
        await page.locator('#empty-list').click();
        await page.locator('#board-photo').waitFor({ state: 'visible' });
        await page.screenshot({ path: out + '/06-empty-list-help.png', fullPage: true });
      }
    }
    delete record.bodyText; results.push({ ...record, result: 'PASS' });
    console.log(JSON.stringify({ scenario, fault, result: 'PASS' }));
    await context.close();
  }
  const context = await browser.newContext({ viewport: { width: 390, height: 844 }, isMobile: true, hasTouch: true,
    userAgent: 'Mozilla/5.0 (Linux; Android 14; Pixel 7) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0.0.0 Mobile Safari/537.36' });
  const page = await context.newPage(); await page.goto(base);
  assert(await page.locator('#install').isDisabled());
  assert(await page.evaluate(() => document.documentElement.scrollWidth <= innerWidth));
  await page.screenshot({ path: out + '/07-mobile.png', fullPage: true }); await context.close();
  await writeFile(out + '/BROWSER_RESULTS.json', JSON.stringify({ result: 'PASS', platform: process.platform, browser: await browser.version(), realDevice: false, cases: results }, null, 2));
} finally { await browser.close(); }
