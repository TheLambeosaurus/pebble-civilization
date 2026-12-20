# Civilization

Grow a riverside camp into a spaceport as you walk. Each morning the valley starts again in the Stone Age. The same peaks, pine trees and river stay in view as the buildings, travelers and vehicles change. The sky follows local time, with stars at night and a warm horizon at dawn and dusk.

**[Download Civilization for Pebble (.pbw)](https://github.com/TheLambeosaurus/pebble-civilization/releases/latest/download/pebble-civilization.pbw)** · [All releases](https://github.com/TheLambeosaurus/pebble-civilization/releases)

<p align="center">
  <img src="docs/civilization.gif" width="300" alt="A settlement develops from a Stone Age camp into a spaceport.">
</p>

A wrist flick takes you through the six ages. When the rocket lifts off, the tour ends and your own settlement returns. Captured on the Pebble Time 2 emulator.

| Stone Age | Ancient | Medieval |
| --- | --- | --- |
| ![Campfire and tents](docs/screenshots/civ-camp.png) | ![Temple](docs/screenshots/civ-temple.png) | ![Castle](docs/screenshots/civ-castle.png) |
| Industrial | Modern | Space Age |
| ![Steam engine](docs/screenshots/civ-factory.png) | ![Skyscrapers](docs/screenshots/civ-city.png) | ![Rocket](docs/screenshots/civ-space.png) |

**Flick again** to end the tour early. The tour leaves your real progress intact.

The watch reads today's steps from Pebble Health once a minute. With no available step data, the caption changes to **DAY CYCLE** and the valley advances on a daily schedule instead. A real count of zero steps still means the Stone Age. Nothing is sent to a phone or server.

| Age | Steps today | Day cycle |
| --- | ---: | --- |
| Stone Age | 0 | Midnight |
| Ancient | 1,000 | 7:40 am |
| Medieval | 2,500 | 10:10 am |
| Industrial | 4,500 | 1:30 pm |
| Modern | 6,500 | 4:50 pm |
| Space Age | 9,000 | 9:00 pm |

Each segment below the age fills as you approach the next milestone. The clock follows the watch's 12/24-hour setting. The battery gauge sits beside the date. Animations run briefly each minute and pause in Quiet Time or below 20% charge. You can still play the wrist tour.

## Installation

Open the downloaded .pbw file with the Pebble app on a paired phone. Grant health access for step progression. The bundle includes aplite, basalt, chalk, diorite, emery, flint and gabbro.

## Development

The Pebble SDK builds from the checked-in art with no extra dependencies. The optional artwork generator and tests use Python 3 and a host C compiler.

```sh
pebble build
pebble install --emulator gabbro
pebble emu-tap --emulator gabbro

cc -Wall -Wextra -Werror test/ages.c -o /tmp/civ-ages && /tmp/civ-ages
python3 -B test/art.py
```

After editing the artwork, run `python3 tools/landscapes.py` to rebuild the six run-length encoded resources. Only the current panorama is cached. Each color index maps to a day, night or 1-bit palette on the watch.

The gallery uses emulator screenshots with step and hour overrides. For a preview, use `CIV_DEBUG="DEBUG_HOUR=11 DEBUG_STEPS=3371" pebble build`. Use -1 for the step count to test Day Cycle. Run a plain `pebble build` afterwards to restore live inputs.

| Round color | Rectangular monochrome |
| --- | --- |
| <img alt="Medieval village with 3371 steps" src="docs/screenshots/medieval.png" width="260"> | <img alt="Medieval village in black and white" src="docs/screenshots/mono.png" width="210"> |
