# True Nature · Evolution

This repository directs the sequence of *The Living Shore*. It combines the environment and animal layers with traces of habitation, the changing profile, the meeting of two hands and the tree growing from their point of contact.

| Location | Responsibility |
| --- | --- |
| `studio/draft/render.cpp`, `compile`, `story.hpp` | Build, frame composition, transitions and order of the layers |
| `studio/draft/passage.hpp`, `trace.hpp`, `relics.hpp`, `harbor.png` | River, tracks, tools and settlement |
| `studio/draft/lineage.hpp`, `echo/lineage.png` | Four stages of the profile transition |
| `studio/draft/meeting.hpp`, `wisdom.h` | Fingertip contact and branching tree |
| `studio/draft/check-motion.cpp` | Camera, profile, contact, weather and marine transition checks |

## Building the film

Use the [music-video studio](https://github.com/dream-unity/music-video/tree/main/studio) to assemble this source with Environment and Life. From the music-video checkout, run `python3 studio/assemble.py ../shore-build`. The build uses the commits in `studio/visuals.lock.json`. To test a new revision, update the evolution pin in your local music-video checkout and assemble into a new directory.

Run the motion checks and inspect the profile transition at 3:32–3:39 and the contact at 4:27. Keep the 30 fps timebase shared by all 8,300 master frames. The browser plays the finished release without fetching this repository.
