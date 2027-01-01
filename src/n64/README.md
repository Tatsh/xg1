# Source organisation

Each source file is one compilation unit of the original build, and its routines are defined in
the order of the original link. Reconstructed C must be derived from disassembly only. Shared game
and SDK sources under `src/common/` compile without Nintendo 64 headers. Rendering, hardware
access, and code bound to Nintendo 64 state layouts remain under `src/n64/` until portable
interfaces are created.

The Nintendo 64 game code is grouped by subsystem:

| Directory    | Contents                                                             |
| ------------ | -------------------------------------------------------------------- |
| `audio`      | Sound effects, music, spatial sound, and the audio task              |
| `effect`     | Combat effects, explosions, particles, flashes, and shadows          |
| `frontend`   | Menus, option screens, track and vehicle selection, and text entry   |
| `graphics`   | Frame buffers, matrices, lighting, sprites, and viewport overlays    |
| `hud`        | The race heads-up display                                            |
| `input`      | Controllers and rumble                                               |
| `libultra`   | Nintendo 64 SDK code and hardware headers                            |
| `monitor`    | The cartridge development monitor and its host transfers             |
| `pak`        | Controller Pak dialogs, file manager, and transfers                  |
| `pickup`     | Score and track pickups                                              |
| `race`       | Race setup, racers, physics, AI, and cameras                         |
| `resource`   | ROM access, the LZSS and LZHUF decoders, resources, and localization |
| `results`    | Race results, notifications, and presentations                       |
| `runtime`    | Boot, threads, scheduling, memory, and interrupts                    |
| `save`       | Game saves, driver profiles, and records                             |
| `scene`      | Scene objects, animation, lens flares, and play lists                |
| `text`       | Fonts and text layout                                                |
| `tournament` | Tournament brackets and rosters                                      |
| `track`      | Track paths, collision, portals, and fields                          |
| `transition` | Screen transitions and wipes                                         |
| `weapon`     | Weapons, mounts, and projectiles                                     |

Each directory with C sources lists its files in its own `CMakeLists.txt` and builds a static
library. Parent directories add their children. The `xg1` target builds all directory archives.
In the cartridge build, IDO sources compile into external objects archived with their directory's
GCC objects. SN64 sources use a separate object target with their compiler launcher before
archiving. Host builds use the host compiler for all sources. Per-unit flags remain local to the
source directory.
