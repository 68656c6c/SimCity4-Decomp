# SimCity 4 decompilation

This project reconstructs the source code of SimCity 4 as it could have been written by its original developers. Compiled with the
original tools, that source must produce exactly the program that was sold, byte for byte. Matching bytes is only the first step: the
goal is idiomatic, well-structured C++ with meaningful names, which people can read, understand and build on.

## Progress

**1. Matching: does our source compile to the original bytes?**

![Share of the executable that matches](docs/img/overview_matching.svg)

6,058.1 KB of 6,449.9 KB of code. The target is all of it.

**2. Structural: is it built the way a C++ programmer would build it?**

![Structural issues: added, resolved and left](docs/img/overview_structure.svg)

An issue is a place that breaks one of our [structural rules](docs/structural-rules.md), counted by scripts. Newly matched functions bring issues with them; clean-up removes them.

**3. Semantic: do the names say what things mean?**

![Function names by strength of the evidence](docs/img/overview_names.svg)

How sure we are that a function has its original name, judged by evidence such as the Mac versions of the game. Weighted by how often each kind of evidence is right, about 23% of the function names are backed so far. For types, members and variables there is no such evidence yet.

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
| No issue found | 21.65% |
| Issues only in the types and declarations they use | 58.06% |
| Issues in their own code | 20.28% |

- **Counted by scripts:** 83,102 issues in 26,283 functions, 3,162 per 1,000 functions (2,920 on 2026-12-03). Third-party code is left out.
- **Since 2026-12-03:** 26,571 came with new functions, 9,704 appeared in existing ones, 14,404 were resolved.
- **Seen only by a reader:** about 39,000 (95% range 35,000 to 45,000), estimated on 2026-12-28 from a random 10% of the functions read by a language model. This overlaps a little with the count of the scripts.
- **Nothing found is not proof** that a function is free of problems. New rules raise the count without the code getting worse; the counts of all dates are then computed again.

How it is measured: [docs/structural-review.md](docs/structural-review.md).

### Names

| Function names | Meaning | Functions | Share |
| --- | --- | ---: | ---: |
| Original, 90%+ sure | the original name, at least 90% likely | 7,407 | 25.21% |
| Probably original | some evidence for it, but weaker or not measured | 1,439 | 4.90% |
| Chosen, no proof | chosen by us or by a contributor; nothing proves or disproves it | 9,873 | 33.61% |
| Evidence against | another name is at least 90% likely, or the evidence speaks against ours | 2,568 | 8.74% |
| No real name | made by a tool, or says little (`F`, `tmp`) | 8,090 | 27.54% |

The chart at the top shows these shares per day, all judged with the evidence of today. Integrated functions only, without those that only pass a call on. For many functions no original name can be found; there the target means a name that somebody has checked against the code. Such checks are not recorded yet.

A name is *generated* when a tool, an address or a counter made it (`FUN_00412345`, `iVar3`, `field_0x34`), *weak* when it says little (`p`, `tmp`), and *chosen* otherwise. **Chosen does not mean right.** On 2026-12-03, 40% of the names were chosen.

| Names in our own code | Generated | Weak | Chosen | Share chosen |
| --- | ---: | ---: | ---: | ---: |
| Functions | 5,125 | 1,787 | 17,379 | 72% |
| Types | 27,708 | 2,019 | 15,578 | 34% |
| Members | 21,019 | 17,115 | 34,705 | 48% |
| Virtual methods | 15,965 | 1,983 | 20,620 | 53% |
| Parameters | 4,572 | 19,291 | 26,385 | 53% |
| Locals | 4,493 | 30,575 | 50,526 | 59% |
| Globals | 3,765 | 13 | 1,279 | 25% |
| Other | 477 | 180 | 5,134 | 89% |
| **All** | 83,124 | 72,963 | 171,606 | 52% |

A type or function that many files declare counts once. How it is counted: [docs/semantic-names.md](docs/semantic-names.md).

**Original names.** For 14,059 of the 34,337 functions in the executable (40.94%) a name the developers used is available: at least 90% likely by measured evidence such as the Mac versions of the game, library code, or a few kinds of case judged by hand. That is not certainty.

| Functions with an original name available | Functions | Share |
| --- | ---: | ---: |
| Our source uses it | 7,407 | 52.69% |
| Our source has another name | 2,428 | 17.27% |
| Our source has a generated name | 959 | 6.82% |
| Our source has a weak name | 457 | 3.25% |
| Only passes a call on, made by a tool, gets no name | 1,079 | 7.67% |
| Not integrated yet | 1,729 | 12.30% |

For another 1,722 functions there is only an estimate; they are not in the table. No evidence is not proof of a wrong name. How the evidence is weighed: [docs/name-evidence.md](docs/name-evidence.md).

14 names chosen or confirmed earlier should be looked at again: the evidence or the source has changed since.

### Matching

|  | Bytes | Share | Functions |
| --- | ---: | ---: | ---: |
| **Game code integrated** | 4,089.3 KB of 4,328.2 KB | **94.48%** | 19,436 of 19,562 |
| Game code near or better | 4,294.8 KB | 99.23% | 19,540 |
| Whole executable integrated | 6,058.1 KB of 6,449.9 KB | 93.93% | 35,426 of 35,649 |

"Integrated" counts functions merged into the source tree plus 1.9 KB of exact matches waiting to be merged. "Near" means the rebuilt bytes differ only slightly from the original.

![Function bytes by region and status](docs/img/progress_regions.svg)

| Region | Functions | KB | Integrated | Near or better | Matched, not integrated KB | Near KB | Draft KB | Rough KB | Not started KB | Set aside KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Game code (0x407000-0x864B60) | 19,562 | 4,328.2 | 94.48% | 99.23% | 0.8 | 205.5 | 30.3 | 3.0 | 0.1 | 0.0 |
| Framework incl. Miles (0x864B60-0x9E0000) | 12,345 | 1,495.5 | 94.34% | 99.25% | 1.1 | 73.3 | 8.9 | 2.3 | 0.0 | 0.0 |
| Libraries and runtime (elsewhere) | 3,742 | 626.2 | 89.10% | 96.27% | 0.0 | 44.9 | 8.8 | 13.2 | 1.3 | 0.0 |

<details>
<summary>Map of the binary, progress over time and what is left to match</summary>

#### Map of the binary

![Map of the binary](docs/img/progress_map.svg)

Every function of `.text` in address order, as wide as its code and coloured by status (green integrated, blue near, purple draft, orange rough, grey not started or set aside).

#### Game code over time

![Integrated game code bytes over time](docs/img/progress_trend.svg)

Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; the first point is code with no dated source file). Latest: 4,089.3 KB (94.48%); this file is rebuilt by `work/burn/mk.py` and can trail the headline numbers above.

#### Where the work is

Game code that is not integrated yet, by status (239.7 KB in all):

| Status | Meaning | Functions | of them >= 1 KB | KB | Share of remaining |
| --- | --- | ---: | ---: | ---: | ---: |
| Matched, not integrated | exact match found; only needs merging | 7 | 0 | 0.8 | 0.33% |
| Near | a few bytes off; usually the cheapest wins | 104 | 61 | 205.5 | 85.74% |
| Draft | compiles, larger differences | 18 | 10 | 30.3 | 12.65% |
| Rough | first pass, structure only | 3 | 1 | 3.0 | 1.25% |
| Not started | no attempt yet | 1 | 0 | 0.1 | 0.03% |

#### By function size (game code)

Cells are functions / KB.

| Size | Functions | KB | Integrated % | Integrated | Matched, not integrated | Near | Draft | Rough | Not started |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| < 64 B | 7,458 | 188.1 | 100.00% | 7,454 / 188.1 | 4 / 0.0 |  |  |  |  |
| 64-255 B | 7,627 | 1,015.6 | 99.63% | 7,602 / 1,011.7 | 1 / 0.1 | 19 / 3.1 | 3 / 0.4 | 1 / 0.2 | 1 / 0.1 |
| 256-1023 B | 3,721 | 1,666.0 | 98.96% | 3,689 / 1,648.1 | 2 / 0.6 | 24 / 14.4 | 5 / 2.4 | 1 / 0.5 |  |
| 1-4 KB | 713 | 1,216.8 | 87.67% | 651 / 1,066.7 |  | 51 / 120.0 | 10 / 27.6 | 1 / 2.4 |  |
| > 4 KB | 43 | 241.9 | 71.91% | 33 / 173.9 |  | 10 / 67.9 |  |  |  |

#### Top classes by remaining bytes

Class names come from the Mac build symbols (`work/gx/winmac.tsv`) or from real class names in the Windows symbols; they cover 52.12% of all function bytes, so this is a partial view.

| Class | Functions | KB | Integrated | Remaining KB | Near KB | Draft KB | Rough or not started KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `cSC4SubBudgetWindow` | 34 | 72.2 | 67.96% | 23.1 | 23.1 | 0.0 | 0.0 |
| `cSC4NetworkTool` | 107 | 76.8 | 79.95% | 15.4 | 9.8 | 5.6 | 0.0 |
| `cSC4ViewInputControlQuery` | 90 | 59.7 | 77.46% | 13.5 | 13.5 | 0.0 | 0.0 |
| `cHTMLDocument` | 71 | 25.7 | 56.06% | 11.3 | 11.3 | 0.0 | 0.0 |
| `cSTEOverlayManager` | 48 | 20.5 | 54.27% | 9.4 | 9.4 | 0.0 | 0.0 |
| `cSC4Airplane` | 32 | 25.0 | 69.24% | 7.7 | 7.7 | 0.0 | 0.0 |
| `cSC4Watercraft` | 50 | 34.8 | 78.66% | 7.4 | 7.4 | 0.0 | 0.0 |
| `cSC4PlumbingSimulator` | 34 | 18.2 | 59.70% | 7.3 | 7.3 | 0.0 | 0.0 |
| `cSTETerrainView3D` | 59 | 31.3 | 78.37% | 6.8 | 6.8 | 0.0 | 0.0 |
| `cHtmlEntities` | 1 | 6.8 | 0.00% | 6.8 | 6.8 | 0.0 | 0.0 |
| `cSC4WinMapView` | 28 | 20.3 | 67.62% | 6.6 | 6.6 | 0.0 | 0.0 |
| `cGZDrawContextRenderToHardware` | 7 | 8.1 | 21.20% | 6.4 | 6.3 | 0.0 | 0.2 |
| `cSC4PowerLineTool` | 18 | 9.3 | 34.31% | 6.1 | 6.1 | 0.0 | 0.0 |
| `cSC4ModelBasedParticlesEffect` | 9 | 11.3 | 47.21% | 6.0 | 3.6 | 2.4 | 0.0 |
| `cSC4DispatchVehicleView` | 22 | 13.6 | 59.38% | 5.5 | 5.5 | 0.0 | 0.0 |
| `cSC4App` | 52 | 42.4 | 86.99% | 5.5 | 5.5 | 0.0 | 0.0 |
| `cGZWin` | 165 | 18.0 | 70.74% | 5.3 | 5.3 | 0.0 | 0.0 |
| `cSC4Demolition` | 9 | 7.3 | 32.44% | 4.9 | 4.9 | 0.0 | 0.0 |
| `cSC4StringSpecificationOccupantFilter` | 4 | 5.1 | 8.23% | 4.7 | 4.7 | 0.0 | 0.0 |
| `cSC4WeatherSimulator` | 34 | 11.3 | 61.24% | 4.4 | 4.4 | 0.0 | 0.0 |
| `cSC4RegionalCity` | 9 | 9.8 | 56.51% | 4.3 | 4.3 | 0.0 | 0.0 |
| `cSTETerrain` | 95 | 40.0 | 89.35% | 4.3 | 4.3 | 0.0 | 0.0 |
| `cSC4AudioPreferencesWinProc` | 19 | 10.4 | 60.03% | 4.2 | 4.2 | 0.0 | 0.0 |
| `cSC4Helicopter` | 36 | 29.9 | 86.46% | 4.1 | 4.1 | 0.0 | 0.0 |
| `cSC4DemandSimulator` | 26 | 18.9 | 79.38% | 3.9 | 0.0 | 3.9 | 0.0 |

</details>

<sub>Last updated 2026-12-30 (newest date in the progress data).</sub>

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
the data in `work/` (`./sc4 readme`). Edit `docs/README.tpl.md`, not `README.md`.</sub>
