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
| **Game code integrated** | 3,982.9 KB of 4,328.3 KB | **92.02%** | 19,309 of 19,561 |
| Game code near or better | 4,240.1 KB | 97.96% | 19,486 |
| Whole executable integrated | 5,865.0 KB of 6,449.9 KB | 90.93% | 34,844 of 35,648 |

"Integrated" counts functions merged into the source tree plus 7.7 KB of exact matches waiting to be merged. "Near" means the rebuilt bytes differ only slightly from the original.

### Stages of decompilation

"Decompiled" can mean three things; [docs/decompilation-levels.md](docs/decompilation-levels.md) (a draft) defines them.

| Stage | What it means | Progress | State |
| --- | --- | --- | --- |
| **Matching** | the source compiles to the original bytes | 92.02% of game code, 90.93% of the executable (bytes) | being finished |
| **Structural** | it is built like a C++ program: shared types, real classes, no tricks for the compiler | scripts find no issue in the own code of 78.08% of functions (82.37% of bytes), and in 20.92% when their types count too | rules, tools and a first survey exist; systematic repair has not started |
| **Semantic** | names and comments say what things mean | 51% of names are chosen rather than generated or weak; whether they are right is not measured | names are counted; giving the rest good names has not started systematically |

### By region and status

![Function bytes by region and status](docs/img/progress_regions.svg)

| Region | Functions | KB | Integrated | Near or better | Matched, not integrated KB | Near KB | Draft KB | Rough KB | Not started KB | Set aside KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Game code (0x407000-0x864B60) | 19,561 | 4,328.3 | 92.02% | 97.96% | 4.2 | 257.2 | 76.9 | 11.1 | 0.1 | 0.0 |
| Framework incl. Miles (0x864B60-0x9E0000) | 12,345 | 1,495.5 | 90.83% | 98.26% | 1.4 | 111.1 | 19.9 | 3.9 | 0.0 | 2.3 |
| Libraries and runtime (elsewhere) | 3,742 | 626.2 | 83.64% | 91.21% | 2.0 | 47.4 | 13.2 | 27.2 | 14.6 | 0.0 |

### Map of the binary

![Map of the binary](docs/img/progress_map.svg)

Every function of `.text` in address order, as wide as its code and coloured as in the tables above (green integrated, blue near, purple draft, orange rough, grey not started or set aside).

### Game code over time

![Integrated game code bytes over time](docs/img/progress_trend.svg)

Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; the first point is code with no dated source file). Latest: 3,982.9 KB (92.02%); this file is rebuilt by `work/burn/mk.py` and can trail the headline numbers above.

### Structural issues

![Structural issues over time](docs/img/structure_issues.svg)

An issue is a place that breaks one of the [structural rules](docs/structural-rules.md).

- **Counted by scripts: 86,055** in 26,116 functions (third-party code left out), 3,295 per 1,000 functions; on 2026-12-03 it was 2,920. The total grows because newly matched functions bring their issues with them.
- **Seen only by a reader: about 39,000** (95% range 35,000 to 45,000). This is an estimate from a random 10% of the functions, read by a language model on 2026-12-28 and corrected by an audit. It overlaps a little with the scripts' count.
- **Nothing found is not proof:** such a function may still have problems. New rules raise the count without the code getting worse; the script counts of all dates are then computed again.

![Structural issues added and resolved](docs/img/structure_changes.svg)

Since 2026-12-03: 25,605 issues came with new functions, 8,827 appeared in existing ones and 9,608 were resolved (net changes from one day with commits to the next, `work/struct_history.tsv`). How it is measured: [docs/structural-review.md](docs/structural-review.md).

### Names

![Names over time](docs/img/semantic_names.svg)

A name is *generated* when a tool, an address or a counter made it (`FUN_00412345`, `iVar3`, `field_0x34`), *weak* when it says little (`p`, `tmp`), and *chosen* otherwise. **Chosen does not mean right.** On 2026-12-03, 40% of the names were chosen.

| Names in our own code | Generated | Weak | Chosen | Share chosen |
| --- | ---: | ---: | ---: | ---: |
| Functions | 5,161 | 1,819 | 17,181 | 71% |
| Types | 28,012 | 2,060 | 15,198 | 34% |
| Members | 20,603 | 17,375 | 33,878 | 47% |
| Virtual methods | 16,184 | 2,013 | 20,203 | 53% |
| Parameters | 5,141 | 19,423 | 25,411 | 51% |
| Locals | 4,742 | 30,951 | 48,454 | 58% |
| Globals | 3,843 | 13 | 1,231 | 24% |
| Other | 481 | 188 | 4,925 | 88% |
| **All** | 84,167 | 73,842 | 166,481 | 51% |

A type or function that many files declare counts once. How it is counted: [docs/semantic-names.md](docs/semantic-names.md).

**Original names.** For 11,245 of the 34,352 functions in the executable (32.73%) a name the developers used is available: at least 90% likely by measured evidence such as the Mac versions of the game, library code, or a few kinds of case judged by hand. That is not certainty.

| Functions with an original name available | Functions | Share |
| --- | ---: | ---: |
| Our source uses it | 6,224 | 55.35% |
| Our source has another name | 1,550 | 13.78% |
| Our source has a generated name | 553 | 4.92% |
| Our source has a weak name | 120 | 1.07% |
| Only passes a call on, made by a tool, gets no name | 1,079 | 9.60% |
| Not integrated yet | 1,719 | 15.29% |

For another 2,189 functions there is only an estimate; they are not in the table. No evidence is not proof of a wrong name. How the evidence is weighed: [docs/name-evidence.md](docs/name-evidence.md).

### Where the work is

Game code that is not integrated yet, by status (349.5 KB in all):

| Status | Meaning | Functions | of them >= 1 KB | KB | Share of remaining |
| --- | --- | ---: | ---: | ---: | ---: |
| Matched, not integrated | exact match found; only needs merging | 36 | 1 | 4.2 | 1.21% |
| Near | a few bytes off; usually the cheapest wins | 177 | 76 | 257.2 | 73.58% |
| Draft | compiles, larger differences | 50 | 22 | 76.9 | 22.01% |
| Rough | first pass, structure only | 20 | 3 | 11.1 | 3.18% |
| Not started | no attempt yet | 5 | 0 | 0.1 | 0.03% |

### By function size (game code)

Cells are functions / KB.

| Size | Functions | KB | Integrated % | Integrated | Matched, not integrated | Near | Draft | Rough | Not started |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| < 64 B | 7,458 | 188.1 | 99.79% | 7,414 / 187.5 | 27 / 0.2 | 3 / 0.0 | 2 / 0.1 | 7 / 0.2 | 5 / 0.1 |
| 64-255 B | 7,626 | 1,015.6 | 99.06% | 7,562 / 1,005.1 | 5 / 0.9 | 42 / 7.1 | 13 / 2.0 | 4 / 0.5 |  |
| 256-1023 B | 3,721 | 1,666.0 | 97.42% | 3,643 / 1,621.7 | 3 / 1.2 | 56 / 32.8 | 13 / 7.4 | 6 / 2.8 |  |
| 1-4 KB | 713 | 1,216.8 | 83.37% | 625 / 1,012.5 | 1 / 1.9 | 65 / 143.6 | 19 / 51.1 | 3 / 7.6 |  |
| > 4 KB | 43 | 241.9 | 62.81% | 29 / 151.9 |  | 11 / 73.6 | 3 / 16.4 |  |  |

### Top classes by remaining bytes

Class names come from the Mac build symbols (`work/gx/winmac.tsv`) or from real class names in the Windows symbols; they cover 52.09% of all function bytes, so this is a partial view.

| Class | Functions | KB | Integrated | Remaining KB | Near KB | Draft KB | Rough or not started KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `cSC4SubBudgetWindow` | 34 | 72.2 | 67.96% | 23.1 | 23.1 | 0.0 | 0.0 |
| `cSC4NetworkTool` | 107 | 76.8 | 77.06% | 17.6 | 8.4 | 9.2 | 0.0 |
| `cSC4ParticlesEffect` | 17 | 20.1 | 32.61% | 13.6 | 13.6 | 0.0 | 0.0 |
| `cSC4ViewInputControlQuery` | 90 | 59.7 | 77.46% | 13.5 | 13.5 | 0.0 | 0.0 |
| `cHTMLDocument` | 71 | 25.7 | 56.06% | 11.3 | 11.3 | 0.0 | 0.0 |
| `cSC4Watercraft` | 50 | 34.8 | 68.29% | 11.0 | 11.0 | 0.0 | 0.0 |
| `cSTEOverlayManager` | 48 | 20.5 | 48.47% | 10.6 | 6.3 | 4.3 | 0.0 |
| `cSC4App` | 52 | 42.4 | 79.20% | 8.8 | 8.8 | 0.0 | 0.0 |
| `cSC4PlumbingSimulator` | 34 | 18.2 | 56.36% | 7.9 | 7.9 | 0.0 | 0.0 |
| `cSTETerrain` | 95 | 40.0 | 80.77% | 7.7 | 7.0 | 0.7 | 0.0 |
| `cSC4Airplane` | 32 | 25.0 | 69.24% | 7.7 | 7.7 | 0.0 | 0.0 |
| `cSTETerrainView3D` | 59 | 31.3 | 75.85% | 7.6 | 6.8 | 0.8 | 0.0 |
| `SC4ViewUtilities` | 27 | 14.0 | 50.63% | 6.9 | 6.9 | 0.0 | 0.0 |
| `cRZHTTPClient` | 19 | 14.3 | 51.71% | 6.9 | 0.0 | 3.8 | 3.1 |
| `cHtmlEntities` | 1 | 6.8 | 0.00% | 6.8 | 6.8 | 0.0 | 0.0 |
| `cSC4WinMapView` | 28 | 20.3 | 67.62% | 6.6 | 0.0 | 6.6 | 0.0 |
| `cSC4TrafficSimulator` | 55 | 59.8 | 89.07% | 6.5 | 3.8 | 2.7 | 0.0 |
| `cGZDrawContextRenderToHardware` | 7 | 8.1 | 21.20% | 6.4 | 6.3 | 0.0 | 0.2 |
| `cSC4PowerLineTool` | 18 | 9.3 | 34.31% | 6.1 | 2.8 | 3.3 | 0.0 |
| `cSC4ModelBasedParticlesEffect` | 9 | 11.3 | 47.21% | 6.0 | 3.6 | 2.4 | 0.0 |
| `cSC4WinCalloutBox` | 26 | 8.1 | 29.91% | 5.7 | 5.7 | 0.0 | 0.0 |
| `cSC4DispatchVehicleView` | 22 | 13.6 | 59.38% | 5.5 | 5.5 | 0.0 | 0.0 |
| `cGZPersistResourceFactory` | 10 | 6.1 | 8.99% | 5.5 | 0.0 | 5.5 | 0.0 |
| `cGZWin` | 165 | 18.0 | 70.74% | 5.3 | 5.3 | 0.0 | 0.0 |
| `cSC4SignpostOccupant` | 12 | 7.2 | 27.51% | 5.2 | 5.2 | 0.0 | 0.0 |

<sub>Last updated 2026-12-29 (newest date in the progress data).</sub>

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
`work/fndb.tsv`, `work/burn/daily.tsv` and `work/struct_history.tsv` (`./sc4 readme`). Edit
`docs/README.tpl.md`, not `README.md`.</sub>
