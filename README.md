# True Nature · Deep time

The draft follows the 48 kHz recording for 8,300 frames at 30 fps. The camera stays locked on the original 2904 × 1080 coast. Each sung repetition advances a different event.

| Song time | What to watch |
| --- | --- |
| 0:13–0:40 | The breathing shore and whale, fingerprint, salt under magnification, rain on cane, gulls and growing roots |
| 0:43–0:55 | Two reflections meet, a spine releases its light and the bank records footsteps |
| 0:56–1:41 | A chambered shell accretes around a spiral. A paired fin takes weight, bends and releases as the animals reach land |
| 1:46–2:22 | A moonlit river becomes tree rings. Dinosaurs pass the old pine. Mineral seams close before the incoming light |
| 2:23–2:50 | The impact obscures the shore. A turtle reappears, foliage returns and erosion exposes a fossil |
| 2:50–3:12 | A feather grows, bends and lifts as mammoths cross the glacial valley |
| 3:12–3:39 | A flood takes a stone tool and brings driftwood. The hands reach separately before firelight reveals four profiles |
| 3:39–4:07 | The shore carries horses, woven shelter, nets, a village, boats and a city |
| 4:07–4:37 | Human hands transform in opposing directions. Their index fingers meet in the centre at 4:27, then a crown and roots grow from the contact |

The story starts in the present, reaches into deep time and returns. The last million years begin with the ice-age passage. These are representative lineages and symbolic echoes. The hand shapes and profiles are artistic studies. The song does not supply a uniform geological timescale.

## Build without changing the player

Check out the matching `draft/true-nature-deep-time` branches of all three visual repositories. Use the original recording checkout at `df39518` as a read-only input. Linux needs Python 3.9+, Git, Bash, a C++17 compiler, Cairo, pkg-config, FFmpeg with libx264, ffprobe and Node. From this checkout run the following commands with the siblings shown.

```sh
python3 assemble-review.py ../music-video-environment ../music-video-life ../music-video ../shore-review
cd ../shore-review/studio/draft
./compile
./render -s 0 .033333 14.70 19.90 30 49.56 68.17 93.10 119.5 143.73 151 178.4 207.54 211.04 215 267 274
g++ -O2 -std=c++17 check-motion.cpp $(pkg-config --cflags --libs cairo) -o check-motion
./check-motion
seq 0 13 | xargs -n 1 -P 4 ./encode
./mux
cd ..
node test.cjs
```

The assembler refuses duplicate paths and destinations inside the checkouts. The output directory contains the review tools and audio. No source repository hosts an extra copy of the movie. The encoder in the recording checkout defaults to higher bitrates than the compact review export.

## Ownership

Evolution owns the score, montage, habitation, comparative anatomy, profiles, human hands and the symbolic final tree. `inheritance.hpp` contains the central studies. `meeting.hpp` solves each hand from its fingertip and `check-motion.cpp` checks the projected meshes throughout contact. Life owns living organisms and their artwork. Environment owns the projection, weather, terrain, water and rail.
