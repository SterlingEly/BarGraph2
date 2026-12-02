// Host-side PebbleKit event regression checks (node tests/pkjs.js).
var assert = require('node:assert/strict');
var fs = require('node:fs');
var vm = require('node:vm');
var handlers = {}, sent = [], opened = [], cache = 'null', writes = 0;
var context = {
  require: function () { return {buildUrl: function (p, s) { return JSON.stringify({platform: p, settings: s}); }}; },
  console: { log: function () {} },
  localStorage: {getItem: function () {return cache;}, setItem: function (k, v) {cache = v; writes++;}},
  Pebble: {
    addEventListener: function (k, fn) { handlers[k] = fn; },
    getActiveWatchInfo: function () { return { platform: 'flint' }; },
    openURL: function (url) { opened.push(JSON.parse(url)); },
    sendAppMessage: function (m) { sent.push(JSON.parse(JSON.stringify(m))); }
  }
};
vm.runInNewContext(fs.readFileSync(require('node:path').join(__dirname, '../src/pkjs/index.js'), 'utf8'), context);
handlers.ready();
handlers.showConfiguration();
assert.deepEqual(opened[0], {platform: 'bw', settings: {}});
[undefined, {response:'CANCELLED'}, {response:'null'}, {response:'[]'}, {response:'%'}, {response:'{"Show24h":"false"}'}].forEach(handlers.webviewclosed);
assert.equal(writes, 0);
assert.equal(sent.length, 0);
handlers.webviewclosed({response: encodeURIComponent('{"BackgroundColor":"#00aa55","Show24h":false,"ShowTrack":true,"hasOwnProperty":null}')});
assert.equal(writes, 1);
assert.deepEqual(sent.pop(), {BackgroundColor: 0x00aa55, Show24h: 0, ShowTrack: 1});
handlers.ready();
assert.deepEqual(sent.pop(), {BackgroundColor: 0x00aa55, Show24h: 0, ShowTrack: 1});
console.log('Bar Graph 2 PKJS settings fixtures passed');
