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
    ['factory', 'cancel'], ['factory', 'download'], ['factory', 'write'], ['factory', 'verify'], ['update', 'close'], ['factory', 'connection'],
  ]) {
    const context = await browser.newContext({ viewport: { width: 1280, height: 1000 }, permissions: ['clipboard-read', 'clipboard-write'] });
    const page = await context.newPage(), errors = [], dialogs = [];
    page.on('pageerror', e => errors.push(e.message));
    page.on('dialog', async d => { dialogs.push(d.type()); await d.dismiss(); });
    if (fault === 'download') await page.route('**/firmware/app.bin', r => r.fulfill({ status: 503, body: 'Synthetic download failure' }));
    await page.goto(base + '?scenario=' + scenario + '&fault=' + fault);
    await page.waitForFunction(() => !!window.__r14Test);
    assert.equal(await page.locator('#device-help').isVisible(), false);
    assert(await page.locator('#battery-warning').isVisible());
    const warning = await page.locator('#battery-warning').boundingBox(), install = await page.locator('#install').boundingBox();
    assert(warning.y + warning.height <= install.y && warning.y < 1000, 'Battery warning is visible above install');
    assert.equal(await page.locator('#tf-download').getAttribute('href'), 'https://pan.baidu.com/s/1rKlCPF4qCJf15lzuXRFaZQ?pwd=dkfk');
    assert((await page.locator('#tf-code').innerText()).includes('dkfk'));
    assert(await page.locator('.tf-qr img').evaluate(img => img.complete && img.naturalWidth > 0));
    if (scenario === 'factory' && !fault) {
      await page.locator('#copy-code').click();
      assert.equal(await page.evaluate(() => navigator.clipboard.readText()), 'dkfk');
      assert.equal(await page.evaluate(() => window.__r14Test.record.requests), 0);
    }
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
      waiting: !document.querySelector('#waiting-indicator').hidden,
      helpHidden: document.querySelector('#device-help').hidden,
      bodyText: document.body.innerText }));
    assert.equal(record.requests, 1); assert.equal(record.userGesture, true); assert.equal(record.resets, 0);
    assert.equal(record.progressHidden, !!fault);
    assert.equal(record.waiting, false, 'Terminal state stops animation');
    assert.equal(record.helpHidden, true, 'Cancel does not automatically show empty-list photo');
    assert.equal(dialogs.length, 0, 'No secondary confirmation dialog');
    assert.deepEqual(errors, []);
    for (const state of record.states.filter(s => ['CHECKING_FILES', 'CONNECTING', 'CHECKING', 'RECHECKING', 'ERASING', 'VERIFYING', 'CLOSING'].includes(s.state))) {
      assert(state.progressHidden); assert(state.waiting); assert.equal(state.connectionNote, '请耐心等待，请保持 USB 线连接。');
    }
    for (const state of record.states.filter(s => s.state !== 'COMPLETE' && !s.progressHidden)) {
      assert(state.progressValue < state.progressMax, 'No full bar before completion');
      assert(!state.progressText.includes('100%'), 'No premature 100%');
      assert.match(state.progressText, /下载进度|写入进度/);
    }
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
        await page.evaluate(() => { Object.defineProperty(navigator.clipboard, 'writeText', { configurable: true, value: async () => { throw new Error('denied'); } }); });
        await page.locator('#copy-code').click();
        await page.waitForFunction(() => document.querySelector('#copy-result').textContent.includes('Ctrl+C'));
        assert(await page.locator('#install').isEnabled(), 'Clipboard denial must not block installation');
        await page.locator('#empty-list').click();
        await page.locator('#board-diagram').waitFor({ state: 'visible' });
        await page.waitForFunction(() => { const img = document.querySelector('#board-diagram'); return img.complete && img.naturalWidth > 0; });
        await page.screenshot({ path: out + '/06-empty-list-help.png', fullPage: true });
        await page.locator('#device-help').screenshot({ path: out + '/08-hardware-help.png' });
        for (const [selector, filename] of [
          ['a[href="help/windows-port.html"]', '09-windows-help'],
          ['.card-resources a[href="help/power-on.html"]', '10-power-on-help'],
        ]) {
          const opened = context.waitForEvent('page'); await page.locator(selector).click();
          const help = await opened; await help.waitForLoadState('load');
          assert(help.url().includes('/help/'));
          assert(await help.locator('img').evaluateAll(imgs => imgs.length > 0 && imgs.every(i => i.complete && i.naturalWidth > 0)));
          assert(await help.evaluate(() => document.documentElement.scrollWidth <= innerWidth));
          await help.screenshot({ path: out + '/' + filename + '.png', fullPage: true });
          if (filename === '09-windows-help') {
            await help.getByRole('link', { name: '安装页的接线步骤' }).click();
            await help.locator('#board-diagram').waitFor({ state: 'visible' });
          }
          await help.close();
        }
      }
    }
    delete record.bodyText; results.push({ ...record, result: 'PASS' });
    console.log(JSON.stringify({ scenario, fault, result: 'PASS' }));
    await context.close();
  }
  // Hold real test-port operations to inspect live CSS motion while waiting.
  // This gate exists only in the synthetic fixture, never in the candidate.
  {
    const context = await browser.newContext({ viewport: { width: 1280, height: 1000 } });
    const page = await context.newPage();
    await page.goto(base + '?scenario=update&hold=SELECTING,CONNECTING,CHECKING,VERIFYING,CLOSING');
    await page.locator('#install').click();
    for (const state of ['SELECTING', 'CONNECTING', 'CHECKING', 'VERIFYING', 'CLOSING']) {
      await page.waitForFunction(s => window.__r14Test.record.heldAt === s, state);
      assert.equal(await page.locator('#waiting-indicator').isVisible(), state !== 'SELECTING');
      const text = await page.locator('#status-panel').innerText();
      assert(!text.includes('100%') && !text.includes('可以拔'));
      if (state === 'SELECTING') {
        assert.match(text, /请选择.*连接/); assert(!text.includes('请耐心等待'));
      } else {
        assert(text.includes('请耐心等待，请保持 USB 线连接。'));
        const motion = () => page.locator('#waiting-indicator').evaluate(el => ({ transform: getComputedStyle(el).transform,
          animations: el.getAnimations().map(a => ({ state: a.playState, time: a.currentTime })) }));
        const a = await motion(); await page.waitForTimeout(160); const b = await motion();
        assert(a.animations.some(x => x.state === 'running'));
        assert.notEqual(a.transform, b.transform, 'Indicator keeps moving');
        if (['CHECKING', 'VERIFYING', 'CLOSING'].includes(state)) await page.screenshot({ path: out + '/waiting-' + state.toLowerCase() + '.png', fullPage: true });
      }
      await page.evaluate(() => window.__r14Test.release());
    }
    await page.waitForFunction(() => document.querySelector('#status-panel').dataset.state === 'COMPLETE');
    assert.equal(await page.locator('#waiting-indicator').isVisible(), false);
    assert.equal(await page.locator('#waiting-indicator').evaluate(el => el.getAnimations().length), 0);
    results.push({ case: 'live waiting motion and terminal stop', result: 'PASS', synthetic: true });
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
