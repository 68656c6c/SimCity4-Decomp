# SimCity 4 decompilation

This project reconstructs the source code of SimCity 4 as it could have been written by its original developers. Compiled with the
original tools, that source must produce exactly the program that was sold, byte for byte. Matching bytes is only the first step: the
goal is idiomatic, well-structured C++ with meaningful names, which people can read, understand and build on.

## Progress

**1. Matching: does our source compile to the original bytes?**

![Share of the executable that matches](docs/img/overview_matching.svg)

5,865.0 KB of 6,449.9 KB of code. The target is all of it.

**2. Structural: is it built the way a C++ programmer would build it?**

![Structural issues: added, resolved and left](docs/img/overview_structure.svg)

An issue is a place that breaks one of our [structural rules](docs/structural-rules.md), counted by scripts. Newly matched functions bring issues with them; clean-up removes them.

**3. Semantic: do the names say what things mean?**

![Function names by strength of the evidence](docs/img/overview_names.svg)

How sure we are that a function has its original name, judged by evidence such as the Mac versions of the game. Weighted by how often each kind of evidence is right, about 20% of the function names are backed so far. For types, members and variables there is no such evidence yet.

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
| No issue found | 21.48% |
| Issues only in the types and declarations they use | 57.41% |
| Issues in their own code | 21.10% |

- **Counted by scripts:** 83,946 issues in 26,117 functions, 3,214 per 1,000 functions (2,920 on 2026-12-03). Third-party code is left out.
- **Since 2026-12-03:** 25,598 came with new functions, 9,145 appeared in existing ones, 12,028 were resolved.
- **Seen only by a reader:** about 39,000 (95% range 35,000 to 45,000), estimated on 2026-12-28 from a random 10% of the functions read by a language model. This overlaps a little with the count of the scripts.
- **Nothing found is not proof** that a function is free of problems. New rules raise the count without the code getting worse; the counts of all dates are then computed again.

How it is measured: [docs/structural-review.md](docs/structural-review.md).

### Names

| Function names | Meaning | Functions | Share |
| --- | --- | ---: | ---: |
| Original, 90%+ sure | the original name, at least 90% likely | 6,245 | 21.42% |
| Probably original | some evidence for it, but weaker or not measured | 1,914 | 6.56% |
| Chosen, no proof | chosen by us or by a contributor; nothing proves or disproves it | 10,919 | 37.45% |
| Evidence against | another name is at least 90% likely, or the evidence speaks against ours | 1,766 | 6.06% |
| No real name | made by a tool, or says little (`F`, `tmp`) | 8,315 | 28.52% |

The chart at the top shows these shares per day, all judged with the evidence of today. Integrated functions only, without those that only pass a call on. For many functions no original name can be found; there the target means a name that somebody has checked against the code. Such checks are not recorded yet.

A name is *generated* when a tool, an address or a counter made it (`FUN_00412345`, `iVar3`, `field_0x34`), *weak* when it says little (`p`, `tmp`), and *chosen* otherwise. **Chosen does not mean right.** On 2026-12-03, 40% of the names were chosen.

| Names in our own code | Generated | Weak | Chosen | Share chosen |
| --- | ---: | ---: | ---: | ---: |
| Functions | 5,156 | 1,819 | 17,186 | 71% |
| Types | 28,006 | 2,058 | 15,229 | 34% |
| Members | 20,941 | 17,366 | 33,913 | 47% |
| Virtual methods | 16,129 | 2,014 | 20,385 | 53% |
| Parameters | 4,589 | 19,412 | 25,545 | 52% |
| Locals | 4,700 | 30,950 | 48,486 | 58% |
| Globals | 3,843 | 13 | 1,231 | 24% |
| Other | 477 | 188 | 4,928 | 88% |
| **All** | 83,841 | 73,820 | 166,903 | 51% |

A type or function that many files declare counts once. How it is counted: [docs/semantic-names.md](docs/semantic-names.md).

**Original names.** For 11,245 of the 34,352 functions in the executable (32.73%) a name the developers used is available: at least 90% likely by measured evidence such as the Mac versions of the game, library code, or a few kinds of case judged by hand. That is not certainty.

| Functions with an original name available | Functions | Share |
| --- | ---: | ---: |
| Our source uses it | 6,245 | 55.54% |
| Our source has another name | 1,534 | 13.64% |
| Our source has a generated name | 548 | 4.87% |
| Our source has a weak name | 120 | 1.07% |
| Only passes a call on, made by a tool, gets no name | 1,079 | 9.60% |
| Not integrated yet | 1,719 | 15.29% |

For another 2,189 functions there is only an estimate; they are not in the table. No evidence is not proof of a wrong name. How the evidence is weighed: [docs/name-evidence.md](docs/name-evidence.md).

### Matching

|  | Bytes | Share | Functions |
| --- | ---: | ---: | ---: |
| **Game code integrated** | 3,982.9 KB of 4,328.3 KB | **92.02%** | 19,309 of 19,561 |
| Game code near or better | 4,240.1 KB | 97.96% | 19,486 |
| Whole executable integrated | 5,865.0 KB of 6,449.9 KB | 90.93% | 34,844 of 35,648 |

"Integrated" counts functions merged into the source tree plus 7.7 KB of exact matches waiting to be merged. "Near" means the rebuilt bytes differ only slightly from the original.

![Function bytes by region and status](docs/img/progress_regions.svg)

| Region | Functions | KB | Integrated | Near or better | Matched, not integrated KB | Near KB | Draft KB | Rough KB | Not started KB | Set aside KB |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Game code (0x407000-0x864B60) | 19,561 | 4,328.3 | 92.02% | 97.96% | 4.2 | 257.2 | 76.9 | 11.1 | 0.1 | 0.0 |
| Framework incl. Miles (0x864B60-0x9E0000) | 12,345 | 1,495.5 | 90.83% | 98.26% | 1.4 | 111.1 | 19.9 | 3.9 | 0.0 | 2.3 |
| Libraries and runtime (elsewhere) | 3,742 | 626.2 | 83.64% | 91.21% | 2.0 | 47.4 | 13.2 | 27.2 | 14.6 | 0.0 |

<details>
<summary>Map of the binary, progress over time and what is left to match</summary>

#### Map of the binary

![Map of the binary](docs/img/progress_map.svg)

Every function of `.text` in address order, as wide as its code and coloured by status (green integrated, blue near, purple draft, orange rough, grey not started or set aside).

#### Game code over time

![Integrated game code bytes over time](docs/img/progress_trend.svg)

Cumulative game-code bytes integrated, by the day each source file last changed (`work/burn/daily.tsv`; the first point is code with no dated source file). Latest: 3,982.9 KB (92.02%); this file is rebuilt by `work/burn/mk.py` and can trail the headline numbers above.

#### Where the work is

Game code that is not integrated yet, by status (349.5 KB in all):

| Status | Meaning | Functions | of them >= 1 KB | KB | Share of remaining |
| --- | --- | ---: | ---: | ---: | ---: |
| Matched, not integrated | exact match found; only needs merging | 36 | 1 | 4.2 | 1.21% |
| Near | a few bytes off; usually the cheapest wins | 177 | 76 | 257.2 | 73.58% |
| Draft | compiles, larger differences | 50 | 22 | 76.9 | 22.01% |
| Rough | first pass, structure only | 20 | 3 | 11.1 | 3.18% |
| Not started | no attempt yet | 5 | 0 | 0.1 | 0.03% |

#### By function size (game code)

Cells are functions / KB.

| Size | Functions | KB | Integrated % | Integrated | Matched, not integrated | Near | Draft | Rough | Not started |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| < 64 B | 7,458 | 188.1 | 99.79% | 7,414 / 187.5 | 27 / 0.2 | 3 / 0.0 | 2 / 0.1 | 7 / 0.2 | 5 / 0.1 |
| 64-255 B | 7,626 | 1,015.6 | 99.06% | 7,562 / 1,005.1 | 5 / 0.9 | 42 / 7.1 | 13 / 2.0 | 4 / 0.5 |  |
| 256-1023 B | 3,721 | 1,666.0 | 97.42% | 3,643 / 1,621.7 | 3 / 1.2 | 56 / 32.8 | 13 / 7.4 | 6 / 2.8 |  |
| 1-4 KB | 713 | 1,216.8 | 83.37% | 625 / 1,012.5 | 1 / 1.9 | 65 / 143.6 | 19 / 51.1 | 3 / 7.6 |  |
| > 4 KB | 43 | 241.9 | 62.81% | 29 / 151.9 |  | 11 / 73.6 | 3 / 16.4 |  |  |

#### Top classes by remaining bytes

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

</details>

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
the data in `work/` (`./sc4 readme`). Edit `docs/README.tpl.md`, not `README.md`.</sub>
