# SimCity 4 decompilation

This project reconstructs the source code of SimCity 4 as it could have been written by its original developers. Compiled with the
original tools, that source must produce exactly the program that was sold, byte for byte. Matching bytes is only the first step: the
goal is idiomatic, well-structured C++ with meaningful names, which people can read, understand and build on.

## Progress

**1. Matching: does our source compile to the original bytes?**

![Share of the executable that matches](docs/img/overview_matching.svg)

6,195.6 KB of 6,449.9 KB of code. The target is all of it.

**2. Structural: is it built the way a C++ programmer would build it?**

![Structural issues: added, resolved and left](docs/img/overview_structure.svg)

An issue is a place that breaks one of our [structural rules](docs/structural-rules.md), counted by scripts. Newly matched functions bring issues with them; clean-up removes them.

**3. Semantic: do the names say what things mean?**

![Function names by strength of the evidence](docs/img/overview_names.svg)

How sure we are that a function has its original name, judged by evidence such as the Mac versions of the game. Weighted by how often each kind of evidence is right, about 26% of the function names are backed so far. For types, members and variables there is no such evidence yet.

## More details

### Structure

**What is left, by kind**

![Structural issues by kind](docs/img/structure_kinds.svg)

**Where it is**

![Structural issues by address](docs/img/structure_map.svg)

Each square is 4 KB of the executable, in address order. Grey: not integrated yet or third-party code.

**How far functions are**

| Functions | Share |
| --- | ---: |
| No issue found | 42.87% |
| Issues only in the types and declarations they use | 42.74% |
| Issues in their own code | 14.39% |

- **Counted by scripts:** 41,154 issues in 25,942 functions, 1,586 per 1,000 functions (2,920 on 2026-12-03). Third-party code is left out.
- **Since 2026-12-03:** 26,973 came with new functions, 12,045 appeared in existing ones, 59,095 were resolved.
- **Seen only by a reader:** about 39,000 (95% range 35,000 to 45,000), estimated on 2026-12-28 from a random 10% of the functions read by a language model. This overlaps a little with the count of the scripts.
- **Nothing found is not proof** that a function is free of problems. New rules raise the count without the code getting worse; the counts of all dates are then computed again.

How it is measured: [docs/structural-review.md](docs/structural-review.md).

### Names

| Function names | Meaning | Functions | Share |
| --- | --- | ---: | ---: |
| Original, 90%+ sure | the original name, at least 90% likely | 8,075 | 27.41% |
| Probably original | some evidence for it, but weaker or not measured | 1,706 | 5.79% |
| Chosen, no proof | chosen by us or by a contributor; nothing proves or disproves it | 9,409 | 31.93% |
| Evidence against | another name is at least 90% likely, or the evidence speaks against ours | 2,546 | 8.64% |
| No real name | made by a tool, or says little (`F`, `tmp`) | 7,727 | 26.23% |

The chart at the top shows these shares per day, all judged with the evidence of today. Integrated functions only, without those that only pass a call on. For many functions no original name can be found; there the target means a name that somebody has checked against the code. Such checks are not recorded yet.

A name is *generated* when a tool, an address or a counter made it (`FUN_00412345`, `iVar3`, `field_0x34`), *weak* when it says little (`p`, `tmp`), and *chosen* otherwise. **Chosen does not mean right.** On 2026-12-03, 40% of the names were chosen.

| Names in our own code | Generated | Weak | Chosen | Share chosen |
| --- | ---: | ---: | ---: | ---: |
| Functions | 4,807 | 1,727 | 17,391 | 73% |
| Types | 24,909 | 1,908 | 15,414 | 36% |
| Members | 20,925 | 15,413 | 31,440 | 46% |
| Virtual methods | 11,815 | 1,907 | 22,489 | 62% |
| Parameters | 4,322 | 17,509 | 26,849 | 55% |
| Locals | 3,688 | 29,178 | 51,584 | 61% |
| Globals | 3,765 | 12 | 1,337 | 26% |
| Other | 437 | 154 | 5,145 | 90% |
| **All** | 74,668 | 67,808 | 171,649 | 55% |

A type or function that many files declare counts once. How it is counted: [docs/semantic-names.md](docs/semantic-names.md).

**Original names.** For 14,802 of the 34,337 functions in the executable (43.11%) a name the developers used is available: at least 90% likely by measured evidence such as the Mac versions of the game, library code, or a few kinds of case judged by hand. That is not certainty.

| Functions with an original name available | Functions | Share |
| --- | ---: | ---: |
| Our source uses it | 8,075 | 54.55% |
| Our source has another name | 2,455 | 16.59% |
| Our source has a generated name | 959 | 6.48% |
| Our source has a weak name | 545 | 3.68% |
| Only passes a call on, made by a tool, gets no name | 1,078 | 7.28% |
| Not integrated yet | 1,690 | 11.42% |

For another 2,949 functions there is only an estimate; they are not in the table. No evidence is not proof of a wrong name. How the evidence is weighed: [docs/name-evidence.md](docs/name-evidence.md).

390 names chosen or confirmed earlier should be looked at again: the evidence or the source has changed since.

### Matching

|  | Bytes | Share | Functions |
| --- | ---: | ---: | ---: |
| **Game code integrated** | 4,180.4 KB of 4,328.2 KB | **96.59%** | 19,498 of 19,562 |
| Game code near or better | 4,305.8 KB | 99.48% | 19,550 |
| Whole executable integrated | 6,195.6 KB of 6,449.9 KB | 96.06% | 35,509 of 35,649 |

"Integrated" counts functions merged into the source tree plus 0.5 KB of exact matches waiting to be merged. "Near" means the rebuilt bytes differ only slightly from the original.

![Function bytes by region and status](docs/img/progress_regions.svg)

| Region | Functions | KB | Integrated | Near or better | Matched, not integrated KB | Near KB | Draft KB | Rough KB | Not started KB | Set aside KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Game code (0x407000-0x864B60) | 19,562 | 4,328.2 | 96.59% | 99.48% | 0.5 | 125.4 | 20.1 | 2.4 | 0.0 | 0.0 |
| Framework incl. Miles (0x864B60-0x9E0000) | 12,345 | 1,495.5 | 96.55% | 99.75% | 0.0 | 47.9 | 1.9 | 1.9 | 0.0 | 0.0 |
| Libraries and runtime (elsewhere) | 3,742 | 626.2 | 91.23% | 97.24% | 0.0 | 37.6 | 2.8 | 13.2 | 1.3 | 0.0 |

<details>
<summary>Map of the binary, progress over time and what is left to match</summary>

#### Map of the binary

![Map of the binary](docs/img/progress_map.svg)

Every function of `.text` in address order, as wide as its code and coloured by status (green integrated, blue near, purple draft, orange rough, grey not started or set aside).

#### Game code over time

![Integrated game code bytes over time](docs/img/progress_trend.svg)

Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; the first point is code with no dated source file). Latest: 4,180.4 KB (96.59%); this file is rebuilt by `work/burn/mk.py` and can trail the headline numbers above.

#### Where the work is

Game code that is not integrated yet, by status (148.3 KB in all):

| Status | Meaning | Functions | of them >= 1 KB | KB | Share of remaining |
| --- | --- | ---: | ---: | ---: | ---: |
| Matched, not integrated | exact match found; only needs merging | 6 | 0 | 0.5 | 0.33% |
| Near | a few bytes off; usually the cheapest wins | 52 | 34 | 125.4 | 84.53% |
| Draft | compiles, larger differences | 11 | 7 | 20.1 | 13.52% |
| Rough | first pass, structure only | 1 | 1 | 2.4 | 1.61% |

#### By function size (game code)

Cells are functions / KB.

| Size | Functions | KB | Integrated % | Integrated | Matched, not integrated | Near | Draft | Rough |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| < 64 B | 7,458 | 188.1 | 100.00% | 7,454 / 188.1 | 4 / 0.0 |  |  |  |
| 64-255 B | 7,627 | 1,015.6 | 99.88% | 7,617 / 1,014.2 | 1 / 0.1 | 7 / 1.1 | 2 / 0.2 |  |
| 256-1023 B | 3,721 | 1,666.0 | 99.56% | 3,707 / 1,658.3 | 1 / 0.3 | 11 / 6.4 | 2 / 0.9 |  |
| 1-4 KB | 713 | 1,216.8 | 92.36% | 677 / 1,123.8 |  | 28 / 71.5 | 7 / 19.0 | 1 / 2.4 |
| > 4 KB | 43 | 241.9 | 80.83% | 37 / 195.5 |  | 6 / 46.4 |  |  |

#### Top classes by remaining bytes

Class names come from the Mac build symbols (`work/gx/winmac.tsv`) or from real class names in the Windows symbols; they cover 52.11% of all function bytes, so this is a partial view.

| Class | Functions | KB | Integrated | Remaining KB | Near KB | Draft KB | Rough or not started KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `cSC4SubBudgetWindow` | 34 | 72.2 | 79.69% | 14.7 | 14.7 | 0.0 | 0.0 |
| `cSC4NetworkTool` | 107 | 76.8 | 82.85% | 13.2 | 10.9 | 2.2 | 0.0 |
| `cSC4ViewInputControlQuery` | 90 | 59.7 | 82.56% | 10.4 | 10.4 | 0.0 | 0.0 |
| `cSC4PlumbingSimulator` | 34 | 18.2 | 59.70% | 7.3 | 7.3 | 0.0 | 0.0 |
| `cSC4WinMapView` | 28 | 20.3 | 67.62% | 6.6 | 6.6 | 0.0 | 0.0 |
| `cGZPersistResourceFactory` | 10 | 6.1 | 8.99% | 5.5 | 5.5 | 0.0 | 0.0 |
| `cSTEOverlayManager` | 48 | 20.5 | 75.43% | 5.0 | 5.0 | 0.0 | 0.0 |
| `cSC4Demolition` | 9 | 7.3 | 32.44% | 4.9 | 4.9 | 0.0 | 0.0 |
| `cSC4Airplane` | 32 | 25.0 | 80.38% | 4.9 | 4.9 | 0.0 | 0.0 |
| `cSC4WeatherSimulator` | 34 | 11.3 | 61.24% | 4.4 | 4.4 | 0.0 | 0.0 |
| `cSC4AudioPreferencesWinProc` | 19 | 10.4 | 60.03% | 4.2 | 4.2 | 0.0 | 0.0 |
| `cSTETerrainView3D` | 59 | 31.3 | 87.39% | 4.0 | 4.0 | 0.0 | 0.0 |
| `cSC4DemandSimulator` | 26 | 18.9 | 79.38% | 3.9 | 0.0 | 3.9 | 0.0 |
| `cRZHTTPClient` | 19 | 14.3 | 73.44% | 3.8 | 0.0 | 3.8 | 0.0 |
| `cSC4COMDirector` | 2 | 3.7 | 0.16% | 3.7 | 0.0 | 3.7 | 0.0 |
| `cSTESurfaceWater` | 12 | 7.1 | 49.43% | 3.6 | 3.6 | 0.0 | 0.0 |
| `cSC4ModelBasedParticlesEffect` | 9 | 11.3 | 68.28% | 3.6 | 3.6 | 0.0 | 0.0 |
| `cSC4Watercraft` | 50 | 34.8 | 90.15% | 3.4 | 3.4 | 0.0 | 0.0 |
| `cSC4PropDeveloper` | 15 | 12.9 | 74.49% | 3.3 | 3.3 | 0.0 | 0.0 |
| `cGZHttpService` | 1 | 2.8 | 0.00% | 2.8 | 2.8 | 0.0 | 0.0 |
| `cSC4PowerLineTool` | 18 | 9.3 | 69.48% | 2.8 | 2.8 | 0.0 | 0.0 |
| `cGfxDriverBase` | 3 | 3.0 | 9.77% | 2.7 | 2.7 | 0.0 | 0.0 |
| `cSC4Train` | 17 | 11.5 | 77.12% | 2.6 | 2.6 | 0.0 | 0.0 |
| `cSC4ZoneDeveloper` | 25 | 24.1 | 89.62% | 2.5 | 0.0 | 2.5 | 0.0 |
| `cSC4UndergroundConnectionOccupant` | 22 | 11.6 | 80.04% | 2.3 | 2.3 | 0.0 | 0.0 |

</details>

<sub>Last updated 2026-12-31 (newest date in the progress data).</sub>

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
integrator). On Windows use `sc4.cmd`. Who matched which function is on record in
[`work/credits.tsv`](work/credits.tsv).

<sub>The progress section is generated by `tools/mkreadme.py` from
the data in `work/` (`./sc4 readme`). Edit `docs/README.tpl.md`, not `README.md`.</sub>
