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
| **Game code integrated** | 3,789.2 KB of 4,328.3 KB | **87.55%** | 19,078 of 19,562 |
| Game code near or better | 4,169.1 KB | 96.32% | 19,415 |
| Whole executable integrated | 5,465.0 KB of 6,449.9 KB | 84.73% | 34,190 of 35,648 |

"Integrated" counts functions merged into the source tree plus 25.3 KB of exact matches waiting to be merged. "Near" means the rebuilt bytes differ only slightly from the original.

### By region and status

![Function bytes by region and status](docs/img/progress_regions.svg)

| Region | Functions | KB | Integrated | Near or better | Matched, not integrated KB | Near KB | Draft KB | Rough KB | Not started KB | Set aside KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Game code (0x407000-0x864B60) | 19,562 | 4,328.3 | 87.55% | 96.32% | 5.7 | 379.8 | 135.2 | 18.3 | 5.6 | 0.0 |
| Framework incl. Miles (0x864B60-0x9E0000) | 12,346 | 1,495.5 | 83.88% | 93.46% | 17.1 | 143.3 | 75.9 | 19.5 | 0.2 | 2.3 |
| Libraries and runtime (elsewhere) | 3,740 | 626.2 | 67.31% | 73.43% | 2.5 | 38.3 | 25.8 | 124.4 | 16.1 | 0.0 |

### Map of the binary

![Map of the binary](docs/img/progress_map.svg)

Every function of `.text` in address order, as wide as its code and coloured as in the tables above (green integrated, blue near, purple draft, orange rough, grey not started or set aside).

### Game code over time

![Integrated game code bytes over time](docs/img/progress_trend.svg)

Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; the first point is code with no dated source file). Latest: 3,789.2 KB (87.55%); this file is rebuilt by `work/burn/mk.py` and can trail the headline numbers above.

### Where the work is

Game code that is not integrated yet, by status (544.8 KB in all):

| Status | Meaning | Functions | of them >= 1 KB | KB | Share of remaining |
| --- | --- | ---: | ---: | ---: | ---: |
| Matched, not integrated | exact match found; only needs merging | 41 | 1 | 5.7 | 1.05% |
| Near | a few bytes off; usually the cheapest wins | 337 | 120 | 379.8 | 69.73% |
| Draft | compiles, larger differences | 110 | 40 | 135.2 | 24.83% |
| Rough | first pass, structure only | 30 | 5 | 18.3 | 3.37% |
| Not started | no attempt yet | 7 | 2 | 5.6 | 1.03% |

### By function size (game code)

Cells are functions / KB.

| Size | Functions | KB | Integrated % | Integrated | Matched, not integrated | Near | Draft | Rough | Not started |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| < 64 B | 7,458 | 188.1 | 99.69% | 7,408 / 187.2 | 29 / 0.3 | 4 / 0.1 | 3 / 0.1 | 9 / 0.2 | 5 / 0.1 |
| 64-255 B | 7,626 | 1,015.6 | 98.01% | 7,497 / 994.5 | 5 / 0.9 | 85 / 14.8 | 31 / 4.4 | 8 / 1.0 |  |
| 256-1023 B | 3,721 | 1,666.0 | 94.84% | 3,543 / 1,577.3 | 6 / 2.7 | 128 / 62.9 | 36 / 19.0 | 8 / 4.1 |  |
| 1-4 KB | 714 | 1,218.1 | 74.49% | 567 / 905.5 | 1 / 1.9 | 105 / 213.3 | 35 / 83.1 | 5 / 13.0 | 1 / 1.3 |
| > 4 KB | 43 | 240.6 | 49.46% | 22 / 119.0 |  | 15 / 88.7 | 5 / 28.6 |  | 1 / 4.2 |

### Top classes by remaining bytes

Class names come from the Mac build symbols (`work/gx/winmac.tsv`) or from real class names in the Windows symbols; they cover 52.10% of all function bytes, so this is a partial view.

| Class | Functions | KB | Integrated | Remaining KB | Near KB | Draft KB | Rough or not started KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `cSC4NetworkTool` | 106 | 76.4 | 65.09% | 26.7 | 14.7 | 11.9 | 0.0 |
| `cSC4SubBudgetWindow` | 34 | 72.2 | 67.96% | 23.1 | 23.1 | 0.0 | 0.0 |
| `cSC4ParticlesEffect` | 19 | 21.6 | 30.37% | 15.0 | 15.0 | 0.0 | 0.0 |
| `cSC4TrafficSimulator` | 54 | 57.1 | 75.47% | 14.0 | 14.0 | 0.0 | 0.0 |
| `cSC4Watercraft` | 50 | 34.8 | 60.65% | 13.7 | 13.7 | 0.0 | 0.0 |
| `cSTEOverlayManager` | 48 | 20.5 | 34.14% | 13.5 | 4.6 | 9.0 | 0.0 |
| `cSC4ViewInputControlQuery` | 90 | 59.7 | 77.46% | 13.5 | 5.5 | 7.9 | 0.0 |
| `cSC4Helicopter` | 36 | 29.9 | 56.13% | 13.1 | 13.1 | 0.0 | 0.0 |
| `cSTETerrain` | 95 | 40.0 | 70.79% | 11.7 | 8.9 | 2.8 | 0.0 |
| `cSC4App` | 52 | 42.4 | 73.19% | 11.4 | 9.4 | 2.0 | 0.0 |
| `cHTMLDocument` | 71 | 25.7 | 56.06% | 11.3 | 11.3 | 0.0 | 0.0 |
| `cSC4PlumbingSimulator` | 34 | 18.2 | 56.36% | 7.9 | 7.9 | 0.0 | 0.0 |
| `cRZHTTPClient` | 19 | 14.3 | 46.73% | 7.6 | 0.7 | 3.8 | 3.1 |
| `cSTETerrainView3D` | 59 | 31.3 | 75.85% | 7.6 | 2.8 | 0.8 | 4.0 |
| `cSC4ModelBasedParticlesEffect` | 9 | 11.3 | 34.74% | 7.4 | 1.4 | 6.0 | 0.0 |
| `cSC4ZoneDeveloper` | 26 | 26.2 | 73.19% | 7.0 | 3.9 | 3.2 | 0.0 |
| `SC4ViewUtilities` | 27 | 14.0 | 50.63% | 6.9 | 6.9 | 0.0 | 0.0 |
| `cHtmlEntities` | 1 | 6.8 | 0.00% | 6.8 | 6.8 | 0.0 | 0.0 |
| `cSC4WinMapView` | 28 | 20.3 | 67.62% | 6.6 | 0.0 | 6.6 | 0.0 |
| `cGZDrawContextRenderToHardware` | 6 | 8.0 | 18.49% | 6.5 | 1.4 | 0.2 | 4.8 |
| `cGZWin` | 165 | 18.0 | 64.61% | 6.4 | 6.4 | 0.0 | 0.0 |
| `cSC4PowerLineTool` | 18 | 9.3 | 34.31% | 6.1 | 0.0 | 6.1 | 0.0 |
| `cSC4DemandSimulator` | 26 | 18.9 | 68.28% | 6.0 | 0.0 | 6.0 | 0.0 |
| `cSC4Vehicle` | 29 | 17.3 | 65.87% | 5.9 | 5.9 | 0.0 | 0.0 |
| `cSC4Airplane` | 31 | 23.0 | 75.25% | 5.7 | 2.8 | 2.9 | 0.0 |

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
