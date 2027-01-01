// Store screenshots in other looks (Bar Graph 2), taken from the settings page's live preview: the face's own
// drawing code at the watch's own resolution, so the stills match the emulator pixel for pixel.
//
// Make the pages first with settings_pages.js, then:
//   node themeshots.js PLATFORM PAGES_DIR OUT_DIR
// Needs headless Chromium: npm install (see package.json).
// For another face, change LOOKS (preset labels and switch ids come from that face's settings page).
const chromium = require('@sparticuz/chromium'), puppeteer = require('puppeteer-core'), fs = require('fs'), path = require('path');
const [plat, pages, out] = process.argv.slice(2);
const COLOR = ['basalt', 'chalk', 'emery', 'flint', 'gabbro'].includes(plat) && plat !== 'flint' ? true : false;
const RECT = !['chalk', 'gabbro'].includes(plat);
// Each look: presets to click (by label), switches to set (id: on/off), radio values.
const LOOKS = COLOR ? [
  { name: 'radium', preset: 'Radium', sw: { ShowTrack: true, ShowTips: true } },
  { name: 'paper', preset: 'Paper' },
  { name: 'teal', preset: 'Teal', sw: { ShowTrack: true, ShowTips: true } },
  { name: RECT ? 'center-neon' : 'neon', preset: 'Neon', sw: RECT ? { DigitsCenter: true } : {} },
] : [
  { name: 'black-on-white', radio: 'inv', val: '1' },
  { name: 'unfilled', sw: { ShowTrack: true } },
  { name: 'center', sw: { DigitsCenter: true } },
  { name: 'center-black-on-white', radio: 'inv', val: '1', sw: { DigitsCenter: true, ShowTrack: true } },
];
(async () => {
  const b = await puppeteer.launch({ args: chromium.args, executablePath: await chromium.executablePath() });
  fs.mkdirSync(out, { recursive: true });
  for (const L of LOOKS) {
    const pg = await b.newPage(); await pg.setViewport({ width: 390, height: 844 });
    await pg.goto('file://' + path.resolve(pages, 'bargraph2_' + plat + '.html')); await new Promise(r => setTimeout(r, 1200));
    const r = await pg.evaluate(L => {
      const log = [];
      if (L.preset) { const e = [...document.querySelectorAll('.preset')].find(x => x.getAttribute('aria-label') === L.preset + ' preset'); if (e) e.click(); else log.push('no preset ' + L.preset); }
      if (L.radio) { const e = document.querySelector('input[name="' + L.radio + '"][value="' + L.val + '"]'); if (e) { e.checked = true; e.dispatchEvent(new Event('change', { bubbles: true })); } else log.push('no radio'); }
      for (const id in (L.sw || {})) { const e = document.getElementById(id); if (!e) { log.push('no ' + id); continue; } if (e.checked !== L.sw[id]) e.click(); }
      return log;
    }, L);
    await new Promise(r => setTimeout(r, 2500));   // let the preview's launch finish
    const data = await pg.evaluate(() => document.getElementById('pv').toDataURL('image/png'));
    fs.writeFileSync(out + '/bargraph-' + plat + '-' + L.name + '.png', Buffer.from(data.split(',')[1], 'base64'));
    console.log(plat, L.name, r.join(';') || 'ok');
    await pg.close();
  }
  await b.close();
})().catch(e => { console.error('fail', e.message); process.exit(1); });
