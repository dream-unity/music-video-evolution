# True Nature · The shore score

This repository sets the timing for a single coastal engraving. The player bundles
`score.js` with the water and gull drawings. It uses `lines` for captions, including
the ten intervals that clear the text between phrases.

Call `shoreCue(song.currentTime)` at each paint. The returned values range from
zero to one and gently accent the underlying motion. Zero leaves the water and
gulls moving at their ordinary pace.

| Channel | Musical cue |
| --- | --- |
| `swell` | The shoreline breathes and the tide rises |
| `flow` | Rain and river phrases strengthen the falling water |
| `glint` | Reflections and glass catch the light on the water |
| `flight` | The pair of gulls bank together on their lyric at 27.06 seconds |

Each score row starts with a zero-based caption index, followed by the four levels
in table order. Adjust the levels to change the emphasis. Keeping a single clock
lets the artwork follow pauses and seeks without a separate timer.

Run `node --test score.test.cjs` with Node.js 20 or newer.
