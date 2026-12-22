const test = require('node:test');
const assert = require('node:assert/strict');
const {readFileSync} = require('node:fs');
const {join} = require('node:path');
const {runInNewContext} = require('node:vm');
const source = readFileSync(join(__dirname, 'score.js'), 'utf8');
const {lines, shoreKeys, shoreCue} = runInNewContext(source + '\n({lines, shoreKeys, shoreCue})');

test('caption timing retains the verses, pauses and final line', () => {
  assert.equal(lines.length, 76);
  assert.equal(lines.filter(([, text]) => text).length, 66);
  assert.ok(lines.every(([t, text], i) => t > (i ? lines[i-1][0] : 0) && typeof text === 'string'));
  assert.equal(lines[0][0], 13.12);
  assert.equal(lines.at(-1)[0], 271.77);
  for (let i = 1; i < shoreKeys.length; i++) {
    assert.ok(shoreKeys[i][0] > shoreKeys[i-1][0]);
    if (i < shoreKeys.length - 1) assert.ok(lines.some(([t]) => t === shoreKeys[i][0]));
  }
});

test('every repeated lyric crests on the same motion channel', () => {
  for (const [phrase, channel] of [
    ['The gulls cut silver arcs', 'flight'], ['Then the water rose', 'swell'],
    ['The seas growing tall', 'swell'], ['I bend to the tide', 'swell'],
    ['Rain in the cane', 'flow'], ['A river wore the moon', 'flow'],
    ['Like a ring of glass', 'glint'], ['Started crystal-clear', 'glint']
  ]) {
    const sung = lines.filter(([, text]) => text === phrase);
    assert.ok(sung.length);
    for (const [t] of sung) {
      const level = shoreCue(t)[channel];
      assert.ok(level > shoreCue(t - 0.3)[channel] && level > shoreCue(t + 0.3)[channel]);
    }
  }
});

test('quiet lead-in, continuous motion, deterministic seeking and quiet release', () => {
  const quiet = [0, 0, 0, 0];
  for (const t of [NaN, -1, 0, 0.99, 1, 276.64, 276.67, Infinity]) {
    assert.deepEqual(Object.values(shoreCue(t)), quiet);
  }
  let last = quiet;
  for (let frame = 0; frame <= 16601; frame++) {
    const levels = Object.values(shoreCue(frame / 60));
    levels.forEach((x, i) => assert.ok(x >= 0 && x <= 1 && Math.abs(x - last[i]) < .01));
    last = levels;
  }
  for (const [t, ...expected] of [...shoreKeys].reverse()) {
    assert.deepEqual(Object.values(shoreCue(t)), expected);
  }
});
