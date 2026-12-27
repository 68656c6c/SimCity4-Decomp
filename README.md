# SimCity 4 decompilation

This project rebuilds `SimCity 4.exe` (version 1.1.641) byte-identically from
decompiled C and C++ source. Every function is rewritten by hand (or by an
agent) until the original compiler, Visual C++ .NET 2003 with the game's
flags, emits the exact bytes of the shipped executable. Then the function is
integrated into the source tree, and the whole executable is rebuilt and
compared after every integration. The repository holds the sources, the
toolchain, and the progress data that the numbers below come from.

## Progress

|  | Bytes | Share | Functions |
| --- | ---: | ---: | ---: |
| **Game code integrated** | 3,704.6 KB of 4,328.3 KB | **85.59%** | 18,987 of 19,562 |
| Game code near or better | 4,147.6 KB | 95.83% | 19,393 |
| Whole executable integrated | 5,362.8 KB of 6,449.9 KB | 83.14% | 34,067 of 35,648 |

"Integrated" counts functions merged into the source tree plus 26.2 KB of exact matches waiting to be merged. "Near" means the rebuilt bytes differ only slightly from the original.

### By region and status

![Function bytes by region and status](docs/img/progress_regions.svg)

| Region | Functions | KB | Integrated | Near or better | Matched, not integrated KB | Near KB | Draft KB | Rough KB | Not started KB | Set aside KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Game code (0x407000-0x864B60) | 19,562 | 4,328.3 | 85.59% | 95.83% | 6.5 | 443.0 | 155.2 | 19.9 | 5.6 | 0.0 |
| Framework incl. Miles (0x864B60-0x9E0000) | 12,346 | 1,495.5 | 82.88% | 92.90% | 17.3 | 149.9 | 83.6 | 20.1 | 0.2 | 2.3 |
| Libraries and runtime (elsewhere) | 3,740 | 626.2 | 66.87% | 71.81% | 2.5 | 30.9 | 21.5 | 138.9 | 16.1 | 0.0 |

### Map of the binary

![Map of the binary](docs/img/progress_map.svg)

Every function of `.text` in address order, as wide as its code and coloured as in the tables above (green integrated, blue near, purple draft, orange rough, grey not started or set aside).

### Game code over time

![Integrated game code bytes over time](docs/img/progress_trend.svg)

Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; the first point is code with no dated source file). Latest: 3,704.6 KB (85.59%); this file is rebuilt by `work/burn/mk.py` and can trail the headline numbers above.

### Where the work is

Game code that is not integrated yet, by status (630.2 KB in all):

| Status | Meaning | Functions | of them >= 1 KB | KB | Share of remaining |
| --- | --- | ---: | ---: | ---: | ---: |
| Matched, not integrated | exact match found; only needs merging | 46 | 1 | 6.5 | 1.03% |
| Near | a few bytes off; usually the cheapest wins | 406 | 146 | 443.0 | 70.30% |
| Draft | compiles, larger differences | 129 | 45 | 155.2 | 24.63% |
| Rough | first pass, structure only | 33 | 5 | 19.9 | 3.15% |
| Not started | no attempt yet | 7 | 2 | 5.6 | 0.89% |

### By function size (game code)

Cells are functions / KB.

| Size | Functions | KB | Integrated % | Integrated | Matched, not integrated | Near | Draft | Rough | Not started |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| < 64 B | 7,458 | 188.1 | 99.69% | 7,408 / 187.2 | 29 / 0.3 | 4 / 0.1 | 3 / 0.1 | 9 / 0.2 | 5 / 0.1 |
| 64-255 B | 7,626 | 1,015.6 | 97.87% | 7,486 / 992.6 | 9 / 1.4 | 92 / 16.2 | 31 / 4.4 | 8 / 1.0 |  |
| 256-1023 B | 3,721 | 1,666.0 | 93.22% | 3,489 / 1,550.0 | 7 / 2.9 | 164 / 80.6 | 50 / 26.8 | 11 / 5.6 |  |
| 1-4 KB | 714 | 1,218.1 | 70.56% | 538 / 857.6 | 1 / 1.9 | 129 / 249.1 | 40 / 95.2 | 5 / 13.0 | 1 / 1.3 |
| > 4 KB | 43 | 240.6 | 46.03% | 20 / 110.7 |  | 17 / 97.0 | 5 / 28.6 |  | 1 / 4.2 |

### Top classes by remaining bytes

Class names come from the Mac build symbols (`work/gx/winmac.tsv`) or from real class names in the Windows symbols; they cover 52.05% of all function bytes, so this is a partial view.

| Class | Functions | KB | Integrated | Remaining KB | Near KB | Draft KB | Rough or not started KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `cSC4NetworkTool` | 106 | 76.4 | 64.17% | 27.4 | 15.4 | 11.9 | 0.0 |
| `cSC4SubBudgetWindow` | 34 | 72.2 | 67.96% | 23.1 | 23.1 | 0.0 | 0.0 |
| `cSC4TrafficSimulator` | 54 | 57.1 | 71.95% | 16.0 | 16.0 | 0.0 | 0.0 |
| `cSTETerrain` | 95 | 40.0 | 60.23% | 15.9 | 12.3 | 3.6 | 0.0 |
| `cSC4ParticlesEffect` | 19 | 21.6 | 30.37% | 15.0 | 15.0 | 0.0 | 0.0 |
| `cSC4Watercraft` | 50 | 34.8 | 57.07% | 14.9 | 14.9 | 0.0 | 0.0 |
| `cSC4ViewInputControlQuery` | 90 | 59.7 | 75.96% | 14.4 | 6.4 | 7.9 | 0.0 |
| `cSTEOverlayManager` | 48 | 20.5 | 34.14% | 13.5 | 4.6 | 9.0 | 0.0 |
| `cSC4Helicopter` | 36 | 29.9 | 56.13% | 13.1 | 13.1 | 0.0 | 0.0 |
| `cSC4App` | 52 | 42.4 | 73.19% | 11.4 | 9.4 | 2.0 | 0.0 |
| `cHTMLDocument` | 71 | 25.7 | 56.06% | 11.3 | 11.3 | 0.0 | 0.0 |
| `cSTETerrainView3D` | 59 | 31.3 | 73.45% | 8.3 | 3.6 | 0.8 | 4.0 |
| `cSC4ZoneDeveloper` | 26 | 26.2 | 68.87% | 8.1 | 5.0 | 3.2 | 0.0 |
| `cSC4PlumbingSimulator` | 34 | 18.2 | 56.36% | 7.9 | 7.9 | 0.0 | 0.0 |
| `cSC4GeometrySourcedParticlesEffect` | 5 | 8.6 | 9.60% | 7.8 | 7.8 | 0.0 | 0.0 |
| `cRZHTTPClient` | 19 | 14.3 | 46.73% | 7.6 | 0.7 | 3.8 | 3.1 |
| `cSC4DispatchVehicleView` | 22 | 13.6 | 44.22% | 7.6 | 0.0 | 7.6 | 0.0 |
| `cSC4ModelBasedParticlesEffect` | 9 | 11.3 | 34.74% | 7.4 | 1.4 | 6.0 | 0.0 |
| `cSC4AudioPreferencesWinProc` | 19 | 10.4 | 29.95% | 7.3 | 4.2 | 3.1 | 0.0 |
| `SC4ViewUtilities` | 27 | 14.0 | 50.63% | 6.9 | 6.9 | 0.0 | 0.0 |
| `cSC4ResidentialSimulator` | 88 | 33.7 | 79.79% | 6.8 | 4.2 | 2.6 | 0.0 |
| `cSC4Airplane` | 31 | 23.0 | 70.46% | 6.8 | 3.9 | 2.9 | 0.0 |
| `cHtmlEntities` | 1 | 6.8 | 0.00% | 6.8 | 6.8 | 0.0 | 0.0 |
| `cSC4Vehicle` | 29 | 17.3 | 61.43% | 6.7 | 6.7 | 0.0 | 0.0 |
| `cSC4WinMapView` | 28 | 20.3 | 67.62% | 6.6 | 0.0 | 6.6 | 0.0 |

<sub>Last updated 2026-12-27 (newest date in the progress data).</sub>

## Building

The build runs in a Windows container with the original compilers. See
[docs/setup.md](docs/setup.md) for setup, and for how to check one function.

## Contributing

Pick a function, match it, send it in:

    ./sc4 doctor                       # what this machine still needs (docs/setup.md)
    ./sc4 next                         # a random function from the easiest of a random queue
    ./sc4 check .local/work/<VA>/<VA>.cpp
    ./sc4 submit .local/work/<VA>/<VA>.cpp <VA>

Or point your coding agent at [AGENTS.md](AGENTS.md): it has everything an
agent needs to run that loop on its own. [CONTRIBUTING.md](CONTRIBUTING.md)
explains how work is shared (no claiming, separate submission files, one
integrator). On Windows use `sc4.cmd`.

<sub>The progress section is generated by `tools/mkreadme.py` from
`work/fndb.tsv` and `work/burn/daily.tsv` (`./sc4 readme`). Edit
`docs/README.tpl.md`, not `README.md`.</sub>
