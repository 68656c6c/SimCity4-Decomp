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
| **Game code integrated** | 3,517.3 KB of 4,328.3 KB | **81.26%** | 18,785 of 19,562 |
| Game code near or better | 4,046.1 KB | 93.48% | 19,299 |
| Whole executable integrated | 5,091.7 KB of 6,449.9 KB | 78.94% | 33,744 of 35,647 |

"Integrated" counts functions merged into the source tree plus 32.4 KB of exact matches waiting to be merged. "Near" means the rebuilt bytes differ only slightly from the original.

### By region and status

![Function bytes by region and status](docs/img/progress_regions.svg)

| Region | Functions | KB | Integrated | Near or better | Matched, not integrated KB | Near KB | Draft KB | Rough KB | Not started KB | Set aside KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Game code (0x407000-0x864B60) | 19,562 | 4,328.3 | 81.26% | 93.48% | 11.2 | 528.8 | 243.0 | 33.5 | 5.6 | 0.0 |
| Framework incl. Miles (0x864B60-0x9E0000) | 12,346 | 1,495.5 | 79.44% | 90.77% | 18.8 | 169.4 | 110.8 | 24.8 | 0.2 | 2.3 |
| Libraries and runtime (elsewhere) | 3,739 | 626.2 | 61.70% | 64.34% | 2.5 | 16.5 | 7.7 | 197.5 | 18.1 | 0.0 |

### Map of the binary

![Map of the binary](docs/img/progress_map.svg)

Every function of `.text` in address order, as wide as its code and coloured as in the tables above (green integrated, blue near, purple draft, orange rough, grey not started or set aside).

### Game code over time

![Integrated game code bytes over time](docs/img/progress_trend.svg)

Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; the first point is code with no dated source file). Latest: 3,517.3 KB (81.26%); this file is rebuilt by `work/burn/mk.py` and can trail the headline numbers above.

### Where the work is

Game code that is not integrated yet, by status (822.1 KB in all):

| Status | Meaning | Functions | of them >= 1 KB | KB | Share of remaining |
| --- | --- | ---: | ---: | ---: | ---: |
| Matched, not integrated | exact match found; only needs merging | 63 | 1 | 11.2 | 1.36% |
| Near | a few bytes off; usually the cheapest wins | 514 | 177 | 528.8 | 64.32% |
| Draft | compiles, larger differences | 207 | 79 | 243.0 | 29.56% |
| Rough | first pass, structure only | 49 | 10 | 33.5 | 4.08% |
| Not started | no attempt yet | 7 | 2 | 5.6 | 0.68% |

### By function size (game code)

Cells are functions / KB.

| Size | Functions | KB | Integrated % | Integrated | Matched, not integrated | Near | Draft | Rough | Not started |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| < 64 B | 7,458 | 188.1 | 99.65% | 7,406 / 187.2 | 29 / 0.3 | 5 / 0.1 | 3 / 0.1 | 10 / 0.3 | 5 / 0.1 |
| 64-255 B | 7,626 | 1,015.6 | 97.20% | 7,438 / 984.9 | 17 / 2.2 | 119 / 20.8 | 41 / 6.2 | 11 / 1.5 |  |
| 256-1023 B | 3,721 | 1,666.0 | 90.36% | 3,390 / 1,498.6 | 16 / 6.8 | 213 / 105.2 | 84 / 45.2 | 18 / 10.2 |  |
| 1-4 KB | 714 | 1,218.1 | 61.52% | 472 / 747.4 | 1 / 1.9 | 159 / 298.7 | 71 / 147.1 | 10 / 21.6 | 1 / 1.3 |
| > 4 KB | 43 | 240.6 | 36.61% | 16 / 88.1 |  | 18 / 103.9 | 8 / 44.3 |  | 1 / 4.2 |

### Top classes by remaining bytes

Class names come from the Mac build symbols (`work/gx/winmac.tsv`) or from real class names in the Windows symbols; they cover 52.04% of all function bytes, so this is a partial view.

| Class | Functions | KB | Integrated | Remaining KB | Near KB | Draft KB | Rough or not started KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `cSC4NetworkTool` | 106 | 76.4 | 55.99% | 33.6 | 19.3 | 14.3 | 0.0 |
| `cSC4SubBudgetWindow` | 34 | 72.2 | 64.02% | 26.0 | 26.0 | 0.0 | 0.0 |
| `cSC4TrafficSimulator` | 54 | 57.1 | 64.08% | 20.5 | 17.5 | 3.0 | 0.0 |
| `cSTETerrain` | 95 | 40.0 | 56.46% | 17.4 | 13.2 | 4.3 | 0.0 |
| `cSC4ViewInputControlQuery` | 90 | 59.7 | 71.39% | 17.1 | 7.7 | 9.4 | 0.0 |
| `cSC4Watercraft` | 50 | 34.8 | 54.06% | 16.0 | 13.7 | 2.2 | 0.0 |
| `cSC4Helicopter` | 36 | 29.9 | 46.89% | 15.9 | 13.8 | 2.1 | 0.0 |
| `cSTEOverlayManager` | 48 | 20.5 | 25.89% | 15.2 | 4.7 | 10.4 | 0.1 |
| `cSC4ParticlesEffect` | 19 | 21.6 | 30.37% | 15.0 | 15.0 | 0.0 | 0.0 |
| `cSC4App` | 52 | 42.4 | 70.90% | 12.3 | 10.4 | 2.0 | 0.0 |
| `cSTETerrainView3D` | 59 | 31.3 | 62.69% | 11.7 | 5.6 | 2.1 | 4.0 |
| `cSC4ZoneDeveloper` | 26 | 26.2 | 56.62% | 11.4 | 5.0 | 6.4 | 0.0 |
| `cHTMLDocument` | 71 | 25.7 | 56.06% | 11.3 | 11.3 | 0.0 | 0.0 |
| `cSC4MySim` | 64 | 27.3 | 62.65% | 10.2 | 5.3 | 4.9 | 0.0 |
| `cSC4Airplane` | 31 | 23.0 | 60.85% | 9.0 | 6.1 | 2.9 | 0.0 |
| `cSC4ModelBasedParticlesEffect` | 9 | 11.3 | 25.67% | 8.4 | 2.4 | 6.0 | 0.0 |
| `cSC4PlumbingSimulator` | 34 | 18.2 | 54.62% | 8.3 | 7.9 | 0.3 | 0.0 |
| `cSC4DispatchVehicleView` | 22 | 13.6 | 39.91% | 8.2 | 0.2 | 8.0 | 0.0 |
| `cSC4Vehicle` | 29 | 17.3 | 54.08% | 7.9 | 7.9 | 0.0 | 0.0 |
| `cRZHTTPClient` | 19 | 14.3 | 44.55% | 7.9 | 1.0 | 0.0 | 6.9 |
| `cGZLegacyControl` | 43 | 44.5 | 82.37% | 7.9 | 5.3 | 2.6 | 0.0 |
| `cSC4GeometrySourcedParticlesEffect` | 5 | 8.6 | 9.60% | 7.8 | 7.8 | 0.0 | 0.0 |
| `cSC4AudioPreferencesWinProc` | 19 | 10.4 | 29.95% | 7.3 | 4.2 | 3.1 | 0.0 |
| `cGDriver` | 114 | 18.6 | 60.90% | 7.3 | 3.0 | 3.1 | 1.1 |
| `cGZWinGrid` | 76 | 24.0 | 69.79% | 7.2 | 3.4 | 3.9 | 0.0 |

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
