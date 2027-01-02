# Reconstructing the original libraries and file tree

*Survey of 1 January 2027, at commit 7d63abafa; Mac file and symbol lists added the same day. No source has moved because of it; the EA MAD decoder
(`reconstruction/src/icl/EAMad/`, [`gimex_build.md`](gimex_build.md)) is the first group put together this way.*

## Goal

The original program was linked from separate libraries. We want to rebuild them: each function in the library it came from and,
where the evidence reaches, in its original source file. This is requirement 40 of [`decompilation-levels.md`](decompilation-levels.md)
and grade S3.

## Evidence

| Source | What it gives | How far to trust it |
|---|---|---|
| Intel compile records (`tools/gimex_modules.py`, `work/gimex_modules.tsv`) | 101 objects with source path and command line (`cmn\`, `png\`, `jpeg\`, codex) | **Fact** for the list. Only the Intel region; exact address ranges only for anchored modules. The records are not in `work/reference.exe` (header bytes zeroed) |
| Placed public libraries (`reconstruction/place/libs/ranges.txt`) | Lua, zlib, jpeg-6a, STLport, CRT and scion, object by object | **Fact** where placed. scion's object names are its own: only 21 of 72 equal the Mac file name |
| 64-bit Mac pairs (`names/mac64_pairs*.tsv`, `mac64_several.tsv`, by alfrothull) | A `source_file` for about 13,000 functions and 1,500 variables: `SC4000/<Lib>/source/X.cpp`, `GZFrame/<Area>/<Lib>/source/X.cpp` | **A candidate, not a fact.** Caveats below |
| 64-bit Mac file and symbol lists (alfrothull, issue #169; `work/libmap/mac64_tree.tsv`) | The Mac build's 935 object files (895 of the game, 40 of the Mac port) with source paths, 699 header and included-file paths, 41,200 game functions with their file, 1,805 of them static | **As reported** for the Mac build (see below). A candidate for Windows |
| Link order | Libraries are contiguous blocks; files are mostly alphabetical inside a directory | **Inference.** The static initialiser table is nearly useless for object boundaries, and padding gives no signal (all functions are 16-aligned) |
| Exe strings | One PDB path, `c:\SimCity4\SC4000Projects\Ep1\...`; section names `LBMPEG_D`, `STLPORT_` | No `__FILE__`, assert paths or object names found |
| `external/` (`SimCity4.gdt`, Ghidra symbols, Mac analysis; [`external_sources.md`](external_sources.md)) | Unknown | **Not checked:** absent on the machine that did the survey |

### How far the Mac paths go

- **Method, per the contributor:** the Mac program keeps its linker debug map, which names the object file of every function and
  variable. So a Mac function's file is read, not inferred. We cannot verify this: the Mac binary is not in the repository, and we did
  not run the supplied scripts. Only their data tables were used.
- **What agrees with our data:** of the name and file pairs in `names/`, 9,614 of 9,619 (`mac64_pairs.tsv`), all 3,677
  (`mac64_pairs_2.tsv`), all 1,173 (`mac64_several.tsv`) and 1,510 of 1,513 (`mac64_variables.tsv`) are in the lists; so are all 665
  files of `work/libmap/files.tsv`. The 5 functions and 3 variables that are absent are unexplained.
- **The pairing to Windows is still inference.** Published pairs mostly used the file, and often the table slot or the place, as a
  clue, so agreement between neighbouring pairs is partly circular (same file 93.0%, files ascending in 434 of 522 steps).
- **Independent check:** the contributor also supplied 6,726 pairs made without file, neighbour or table slot. We checked their
  results, not how they were made. The next pair in Windows order has the same file 87.0% of the time (shuffled: 0.5%) and the same
  directory 96.1% (shuffled: 8.0%). Of the 6,396 also in the published tables, 99.8% have the same file. This uses a lower threshold
  than the published pairs, so it tests the files; it is not a source of names.
- Other independent checks: all 345 placed Lua functions with a Mac file are in the file named like the object we placed (an easy,
  public-source case).
- That the Mac project's tree equals the Windows one is an inference; the link order agrees with it. The Mac link order itself is
  that of the Mac project, not of the Windows libraries.

### What the lists add

- **Files:** 895 game source files, 230 of them (224 with functions) not in `work/libmap/files.tsv`.
- **Headers:** 655 `.h`/`.inl` paths and 44 included source files, in 62 directories, under `SC4000/`, `GZFrame/` and `Interface/`.
  Each is a file that exists; headers without code are missing, and the lists do not say which functions a header holds.
- **Static functions and variables:** 1,805 static game functions (483 with a Windows address through `names/`) and 4,318 static
  variables, each with its file.
- **Static libraries:** the Mac build links only EASnd, Lua and FreeType (`GZFrame/Graphic/GZFont/Freetype2`) as archives; the rest
  is linked directly. The Windows executable has no "FreeType" string.

## Libraries, in Windows link order

Ranges are measured (majority directory of 31 neighbouring pairs), so **edges are approximate**. Confidence: High = block of at least
100 pairs, compile record or placed object; Medium = smaller block; Low = inference.

| Range | Library | Pairs | Confidence |
|---|---|---|---|
| 4079A0-444480 | SC4000/SC4Advisors | 457 | High |
| 444E40-4E1060 | SC4000/SC4000App | 1062 | High |
| 4E1320-4FA590 | SC4000/SC4Audio | 330 | High |
| 4FA6A0-575500 | SC4000/SC4Automata | 969 | High |
| 5756F0-580A30 | SC4000/SC4Disasters | 166 | High |
| 580BA0-5BFD70 | SC4000/SC4Effects | 313 | High |
| 5BFF80-604920 | SC4000/SC4Lib | 675 | High |
| 605040-662290 | SC4000/SC4Networks | 617 | High |
| 6625F0-68AE46 | SC4000/SC4Res | 284 | High |
| 68B010-734860 | SC4000/SC4Sim | 1083 | High |
| 734B10-7623D0 | SC4000/SC4000App (second block) | 352 | High |
| 762490-7C0EF0 | SC4000/SC4UI | 626 | High |
| 7C1890-7FAF60 | SC4000/SC4000App (third block) | 441 | High |
| 7FB130-80BAD0 | SC4000/S3DLib | 127 | High |
| 80BE90-8105A0 | SC4000/SC4Sim | 32 | Medium |
| 8128A0-823ED0 | GZFrame/Net/RZNetwork (with Win32) | 72 | Medium |
| 823F78-825B58 | EA MAD video decoder (13 functions, no Mac counterpart) | - | Low: own library or part of GZDraw |
| 825BF0-847F10 | GZFrame/Graphic/GZDraw | 109 | High |
| 8480C0-864A90 | unassigned (454 functions, 111 KB) | 0 | Low |
| 864B60-873D20 | GZFrame/Package/EASnd/snd/dev (cmn, win, mix) | 175 | Medium |
| 873DB0-8800A0 | GZFrame/Gonzo | 54 | Medium |
| 8800F0-8809E0 | SC4000/SCLua | 8 | Medium-low |
| 881260-890FC4 | GZFrame/Graphic/SimGLDriverDX7 | 94 | Medium |
| 892A2C-89CF9E | GZFrame/Graphic/GZFont | 48 | Medium |
| 8AE7D0-8B59C0 | GZFrame/Tools/GZLuaScriptServer | 87 | Medium |
| 8B5B70-8CFFA0 | GZFrame/Script/GZLua5/Lib (and Lib/lua) | 484 | High |
| 8D01F0-8D2140 | GZFrame/Graphic/SimGLHelp | 16 | Medium-low |
| 8D2994-8D9360 | GZFrame/Sound/SimRadioD | 40 | Medium |
| 8D9470-90AA54 | GZFrame/GZWWW | 200 | High |
| 90AD2C-90CBF3 | GZFrame/Gimex | 22 | Medium |
| 90D494-933A27 | GZFrame/Rizzo | 455 | High |
| 933AE6-935797 | GZFrame/Tools/GZLog | 14 | Medium-low |
| 93584C-9444CF | GZFrame/Sound/HitMan | 133 | High |
| 945198-94A039 | GZFrame/Sound/Freshness | 91 | Medium |
| 94AF1F-9613EE | GZFrame/Game/GZUIScript | 97 | Medium |
| 9663F8-96D51B | GZFrame/Sound/GZSound | 61 | Medium |
| 96DA30-984587 | GZFrame/Persist/GZPersist (with Win32) | 250 | High |
| 985D40-993340 | GZFrame/Graphic/SimGL (with Win32) | 83 | Medium |
| 99358D-9DC5E8 | GZFrame/GZWin | 966 | High |
| 9DC600-A05400 | CRT, STLport and other third party | - | High where placed |
| A05400-A58BB0 | Gimex (94 objects) and Intel runtime (2) | - | High (records) |
| A58BB0-A640C0 | codex (5 objects) | - | High (records) |

SC4000App appears as three blocks. That suggests sub-libraries or subdirectories flattened into one name; not established.
Whether each directory was one static `.lib` is also an inference from the contiguous, alphabetical blocks.

## Coverage

Functions of kind `code` in `work/fndb.tsv`.

| Best assignment | game (17,588, 4.42 MB) | framework (11,192, 1.52 MB) |
|---|---|---|
| File: Mac pair with a content clue | 7,715 | 3,384 |
| File: position-only Mac pair, neighbours agree | 1,067 | 707 |
| File: position-only Mac pair alone | 238 | 151 |
| File: **interpolated** (unpaired, same file before and after) | 6,160 | 4,182 |
| Directory only (interpolated) | 1,517 | 1,011 |
| Placed object or several files | 5 | 130 |
| Nothing | 886 (188 KB) | 1,627 (296 KB) |

So 86% of game functions and 75% of framework functions have a file name, but only 51% and 38% from a direct Mac pair.

The table counts the published pairs. The independent pairing adds a Mac file for 330 more addresses (220 game, 110 framework),
at its lower threshold. 247 of them had an interpolated file, which it confirms for 177 (directory: 197); 83 had none. With them:
file name for 15,209 game (86.5%) and 8,478 framework (75.8%) functions, by a direct Mac pair for 9,240 (52.5%) and 4,352 (38.9%). In the library
region (3,572), 1,324 are placed with an object name, 342 more are in the Intel region and 1,906 are unidentified.

Interpolated rows are **guesses**: small inline and template functions are kept from the first object that needs them and may come
from a header.

## Data

`work/libmap/libmap.py` reproduces the numbers from tracked files only (`work/fndb.tsv`, `names/mac64_*.tsv`, `ranges.txt`):

- `work/libmap/files.tsv`: source file, first and last address, paired functions and bytes, in link order.
- `work/libmap/libs.tsv`: the measured library blocks (the table above merges some neighbouring rows).
- `venv/Scripts/python.exe work/libmap/libmap.py --tree .local/libmap/tree.tsv` (or any Python 3) also lists the file and evidence of each function.

Both tables hold only addresses, counts and file names. They change when the pairs or `fndb.tsv` change.

`work/libmap/mac64_tree.tsv` is the Mac source tree (paths, and the static library of each object), kept as received; the script does
not write it. The full function lists are attached to issue #169.

## Looking up a path

`tools/filetree.py` (also `./sc4 filetree`) answers where code should go when it is moved. Targets are layout A (`src/` and the
original path). Every answer says how it is known and with what confidence (high, medium, low); none is proof.

    ./sc4 filetree where 00407AD0 cSC4App::Init     # by address or name; all matches are listed
    ./sc4 filetree tree SC4000/SC4Sim --counts      # all known source and header paths; --mac adds the Mac port
    ./sc4 filetree file SC4Advice.cpp               # what belongs in one file, with unpaired Mac names

Each takes `--json`. Addresses are worked out on each call from the tracked tables above. The Mac names by file, with the
independent pairs, are in `work/libmap/filetree_mac.tsv` (alfrothull, issue #169), written by
`python tools/filetree.py build <mac64_symbols.zip>`. `[lib]/object` entries are object names of placed libraries and `EAMad/`
is our own folder; neither is an original path.

## Which directory each source belongs in

`work/libmap/sources.py` gives every integrated source the original directory of its functions, for tasks LR08 to LR21, and the original file (next section):

- `work/libmap/sources.tsv`: one row per source: directory, task, evidence, confidence, the original file with its own evidence and confidence, and a remark.
- `work/libmap/sources_open.tsv`: function by function, the sources with a reason for a look, whatever their confidence: functions in several libraries or directories, edges, no library known, a pair that
  contradicts its surroundings. Most sources of low confidence are not in it, so check both before a move.
- `work/libmap/segments.tsv`: the stretches of one directory in link order. It is finer than `libs.tsv`, which needs 31 neighbouring pairs for a block.

`./sc4 filetree where` answers for one address and takes its pair first. This table answers for a whole source and compares each pair with its surroundings. It has its own rules
for that, because `filetree` gives no answer by position where an address has a pair. When the table was made (1 January 2027), of its 16,047 sources both gave the same directory for 15,385 and another directory of the same library
for 30. `filetree` gave none for 533. They named different libraries for 99, mostly where a pair contradicts its surroundings.

Only the evidence "content pair" says something about the source itself. Every other kind is a guess. All directories and files in the tables are in
`mac64_tree.tsv`. Run the script again when sources or pairs change; `--check` shows whether the tables are current.

| Confidence | Sources of LR08 to LR21 | Evidence |
|---|---|---|
| high | 7,743 | content pair in the library of its surroundings |
| medium | 6,573 | content pair of a template or of a body that several functions share, low-limit pair (`more_pairs.tsv`), position-only pair, or at most 30 unpaired functions between two content pairs of one directory |
| low | 1,762 | longer runs without pairs, weaker clues (class names, position-only pairs, shared headers), between two directories or libraries, functions in several libraries or partly without one, no function in `decompiled.txt` |

407 sources have no library yet; 627 are third-party or Intel code (LR01 to LR07) and 42 belong to GZLua5 (LR23).

920 of the sources of LR08 to LR21 have only template code or code that the compiler makes by itself; the remark says so. For them the directory means: the linker
took the copy from an object of this library. The code itself can come from a header of another one.

**How often the position is right** (`work/libmap/measure_sources.py`): one content pair in five was hidden and placed from the others. The pairs themselves partly used
the position, so the last column counts only hidden pairs that were also found without source file, neighbours and table slot
([issue #169](https://github.com/ploppable-llama/SimCity4-Decomp/issues/169)). Template functions are left out.

| Hidden pairs | Right library | Right directory | Right library, independent pairs only |
|---|---|---|---|
| all placed (10,457 of 10,487) | 99.7% | 99.3% | 99.7% of 6,306 |
| between content pairs (10,116) | 99.9% | 99.8% | 99.9% of 6,095 |
| between distant content pairs (183) | 97.8% | 97.8% | 98.1% of 104 |
| between weaker clues (51) | 100.0% | 98.0% | 100.0% of 28 |
| between two directories of one library (61) | 100.0% | 59.0% | 100.0% of 45 |
| between two libraries (46) | 65.2% | 65.2% | 73.5% of 34 |
| at most 10 functions from another library (419) | 95.9% | 95.7% | 95.9% of 245 |

EASnd is the weak one for directories: 86.4% right in this run, because its `cmn`, `mix` and `win` files alternate. With stretches of 20 pairs hidden at once, the
library is right for 99.8% of 10,162. A second check uses no pair of the function itself: of 1,601 unpaired functions that lie between content pairs and whose class is known from one directory, 95.6%
lie in that library. The measurement covers functions near pairs. It says nothing about the areas below, and it leaves out template code: of 120 paired template
functions, 108 lie in the library of their Mac file, which is only one of those that use them.

**What the segments change in the table above**

- 0x8480C0-0x864A90 (LR28) is very likely GZDraw: 18 position-only pairs there are `nGZDrawSoftRender::cBlitter` functions, and 442 of the 464 sources include `GZDrawSoftRender.h`, a header of this project. That is not proof: most of these sources are `low` in the table.
- Small libraries of their own: GZFrame/Graphic/RZDrawSupport (0x8D6CF0-0x8D9900), GZFrame/Game/GZScript (0x944462-0x945229), and the counterpart of the Mac directory
  GZFrame/Rizzo/RizzoUnix (0x89068A-0x892B08; the name of the Windows directory is unknown).
- SC4000App (LR30): each of the three blocks has its own, mostly alphabetical run of file names. The first has the application, lots and tools (`SC424HourClock` to `WinSC4App`), the second
  only `STE*` (terrain), the third drawing and the view (`SC43DRender` to `SC4ViewUtilities`). The second block of SC4Sim has only the ordinances. That fits separate libraries on Windows. The Mac tree has one folder for all of SC4000App, so
  the table gives all three blocks the directory `SC4000/SC4000App/source`.
- GZWWW starts near 0x8F673E, not at 0x8D9470.

**Areas without a known library** (the 425 sources). The last column is what names and texts in part of these sources show; it was not checked source by source.

| Range | Sources | What is there |
|---|---|---|
| 604BC0-605000 | 19 | tiny functions between SC4Lib and SC4Networks |
| 80EB80-818400 | 106 | `cSC4MadCowPlayerWin` with a video and an audio decoder, then HTTP and FTP code, perhaps of RZNetwork |
| 823EF4-825888 | 16 | the EA MAD decoder (LR29) and three more |
| 8747B0-8791A6 | 41 | a sound system for Windows, with EAX |
| 87C1B0-87FA00 | 14 | the OpenGL driver `nSGLGL::cGDriver` |
| 88F8D0-89064D, 892C50-8933C0 | 10 | timers and processor speed, next to the RizzoUnix counterpart |
| 89D610-8AE16E | 59 | font code, probably FreeType: the last three published pairs before it (two are candidates) and one low-limit pair inside it (8A1A4A) are in `GZFrame/Graphic/GZFont/Freetype2/src`; the executable has no "FreeType" string |
| 8D9930-8F4530 | 120 | a software driver for the DirectX 7 interface, with its own assembler and DirectDraw |
| 94A079-94AEAE | 13 | an MP3 decoder and wave streams |
| 984F9A-985690 | 8 | `cGZThreadService` |
| other edges and single functions | 19 | |

## Which file each source belongs in

`sources.tsv` also names the original file, for tasks LR22 to LR24: `file`, `file_evidence` and `file_confidence`. Only "content pair" is evidence. It says that the Mac edition has the function in this file;
every other kind is a guess: `medium` if the kind is right in at least 95% of the measured cases, otherwise `low`. LR22 asks for content pairs only: these are the rows with `file_evidence` "content pair". Look at those of confidence `low` before a move: most have functions of several files or libraries.

| Task | Library | Sources | high | medium | low | Not known | No file of its own |
|---|---|---|---|---|---|---|---|
| LR22 | SC4Networks | 1,144 | 537 | 445 | 41 | 49 | 72 |
| LR22 | SC4Advisors | 601 | 305 | 180 | 21 | 38 | 57 |
| LR22 | SC4Audio | 406 | 214 | 113 | 25 | 51 | 3 |
| LR22 | SC4Disasters | 250 | 161 | 63 | 7 | 16 | 3 |
| LR23 | GZLua5 | 42 | 28 | 13 | 0 | 1 | 0 |
| LR24 | SC4000App | 3,214 | 1,665 | 1,037 | 96 | 251 | 165 |
| LR24 | SC4Sim | 2,098 | 1,000 | 894 | 46 | 23 | 135 |
| LR24 | SC4Automata | 1,405 | 862 | 397 | 52 | 29 | 65 |
| LR24 | SC4Lib | 1,225 | 564 | 408 | 67 | 128 | 58 |
| LR24 | GZDraw | 1,024 | 77 | 73 | 65 | 806 | 3 |
| LR24 | SC4UI | 928 | 562 | 276 | 30 | 30 | 30 |
| LR24 | SC4Effects | 751 | 281 | 275 | 42 | 94 | 59 |
| LR24 | SC4Res | 520 | 230 | 200 | 16 | 28 | 46 |
| LR24 | GZWin | 511 | 295 | 144 | 33 | 9 | 30 |
| LR24 | EASnd | 298 | 122 | 78 | 37 | 61 | 0 |
| LR24 | S3DLib | 290 | 95 | 137 | 16 | 17 | 25 |
| LR24 | 21 smaller libraries | 1,413 | 583 | 437 | 178 | 131 | 84 |
|  | All | 16,120 | 7,581 | 5,170 | 772 | 1,762 | 835 |

| `file_evidence` | Confidence | What it means | Right file when hidden |
|---|---|---|---|
| content pair | high; medium if the functions around it, or its class, are in another file, if it is the only pair of its file there and breaks the name order, or if part of the source has no file | the pair names the file | - |
| content pair, low limit | low | a pair of `more_pairs.tsv` | not measured; of 234 such pairs 22 turned out wrong and were taken out |
| between content pairs of one file | medium; low if its class or its pair names another file | the nearest fixed points on both sides are in this file | 99.8% of 8,769; low: 44 of 47 |
| class of one file | medium; low if the functions around it are in other files | the Mac edition has all functions of its class in this file | 220 of 220; low: 9 of 11 |
| class mostly of one file | low | the same for at least four fifths of them | 24 of 26 |
| between weaker clues | medium | beside such a class, at the end of a file | 47 of 48 |
| position-only pair | low | the pair names the file, but it was found by its place only; the remark says if the functions around it are in other files | not measured |
| callers of one file | low | all callers with a content pair are in one of the two files around it | 88 of 103 |
| between two files | no file | the remark names one or both | one of the two in 92.9% of 1,058 |
| no file of its own | no file | template code, or code that the compiler makes; it can come from a header | - |

- **Measured** with `work/libmap/measure_sources.py`: one content pair in five hidden and placed from the others. Many class names in our sources come from the Mac pairs, so the hidden functions have the names of 29 December 2026 (`4396a9d9f`), before that. With nothing but the independent pairs (found without file, neighbours and table slot) as fixed points, "between content pairs of one file" is right for 99.8% of 4,835. When stretches of 20 pairs are hidden at once, the kinds of medium confidence are right in at least 98.5%, but between two files one of the two is right in only 70.2% of 1,380.
- **Small functions:** the hidden pairs are mostly larger functions. Of 1,212 unpaired functions between content pairs of one file whose class is in one Mac file, 94.5% agree; without 38 methods in GZLua5, whose class name `cSCLua` is probably wrong there, 97.5%. Most of the rest have less than 50 bytes and can be inline functions of a header.
- **Low in a good place:** a source is also `low` if its own functions are in several libraries, or in several files of one library (194 sources, with the reason "several files" in `sources_open.tsv`), if its directory is `low` and the file is not "between content pairs of one file" (two fixed points of one file settle the directory too), or, for a guess, if its class or its pair names another file than the functions around it.
- **Several files:** the row names the file of its directory with the most functions, and guesses count too. The remark names the others, which can have content pairs of their own.
- **Templates:** where our source has a template but the paired Mac function is an ordinary one, the pair names the file, and the remark says "no template in the Mac program".
- **Inline functions:** for an inline function the Mac file is only one of its users, and the lists do not say which functions are inline. The remark "perhaps inline" marks content pairs whose class is mostly in another file.
- **Fixed points** are the content pairs and the placed Lua objects. File names ascend from one file to the next in 82.6% of 569 steps, but in only 68.5% of the 92 steps where a file has a single fixed point. This is a check only: nothing is placed by it, but a single pair that breaks the order is `medium`. It can be an inline function.
- **Not known:** 806 of the 1,762 are in GZDraw: 445 in the area 0x8480C0-0x864A90, which has no content pair, the others mostly in other long runs without one.

**LR32:** the pairing without position has a file for 330 addresses that the published tables lack. By the interpolation of `tools/filetree.py`, 177 agree with the functions around them, 70 name another file, and 83 lie where the neighbours name none. `sources.py` finds one more that disagrees (0048EEA0). `work/libmap/pairs_against_neighbours.tsv` has the 71, judged one by one:

| Result | Addresses |
|---|---|
| the Windows copy lies in the file around it; 56 of these are templates, and the Mac file is one of their users | 59 |
| wrong pair (7 known before; new: 004FA960, 00626860, 007C3230, 008CD710) | 11 |
| open (00896D2F) | 1 |

For 48 of the 56 templates a known caller lies in the file around it. The other 8 rest on the position. The four new wrong pairs are taken out of `more_pairs.tsv` and `filetree_mac.tsv`.

## Rules for moving files

1. **Evidence first.** A move says what shows it: compile record, placed object, or Mac pairs with content clues.
2. **Guesses are labelled.** Interpolated or position-only assignments are marked as such where they are recorded, so they can be revised.
3. **A move is its own commit**, with no edits to the code beyond what the move needs, and ends with a byte-identical build.
4. **Compiler flags stay with each file** (its `// flags:` line). One original library can mix option sets.
5. **Renames go through the names tooling** (`names/`, [`name-evidence.md`](name-evidence.md)). Directory and file names from the
   Mac build are candidates; names of our own are said to be ours.
6. **Timing:** move soon after a round of pull requests has been merged, and tell contributors, since open pull requests and
   private drafts still use the old paths.
7. **Who moves.** A move also changes `reconstruction/decompiled.txt`, placement files and name files, which contributors do not
   edit. Contributors deliver the checked list of files and their target; the integrator moves.

## What cannot be known

From what is here:

- The contents of headers and which functions were inline in them (the paths of many headers are known, see above); the linker keeps
  one copy of identical or COMDAT bodies.
- Exact translation-unit boundaries where unpaired functions lie between two files, and the order of declarations in headers.
- File names of Windows-only code (DirectDraw, Win32 layers, video decoder): the Mac build has no counterpart.
- Names of static helpers that have no Mac counterpart or pair, and of locals.

## Open tasks

Semantic and structural clean-up work, in order of evidence strength. All are **open**. To take one, claim it with
`./sc4 claims area LR05` (the task's number; see [CONTRIBUTING.md](../CONTRIBUTING.md#clean-up-pull-requests)), and change the status
here when it is taken or done. "Files" counts the files in `work/libmap/files.tsv`. Tasks LR07-LR24 deliver a list of integrated
sources with their target and evidence; the move itself follows the rules above.

| Task | What | Evidence | Status |
|---|---|---|---|
| LR00 | Layout: the original tree (`src/SC4000/SC4Sim/...`), compiler flags kept per file. First change `tools/layout.py`, the build scripts and the tools that read the set folders, so that both layouts build during the move. Moves are mostly the integrator's job | owner's decision, 1 Jan 2027 | decided; tooling open |
| **Intel region** | | | |
| LR01 | `png\`: group its sources out of `src/icl/_unsorted`, anchored modules only | compile records | open |
| LR02 | `jpeg\`: the same | compile records | open |
| LR03 | `cmn\`: the same; list the modules that are not anchored | compile records | open |
| LR04 | codex and the Intel runtime | compile records | open |
| **Placed third-party libraries** | | | |
| LR05 | Lua: one folder, files named like the placed objects | placed objects | open |
| LR06 | zlib and jpeg-6a | placed objects | open |
| LR07 | STLport, CRT (libcmt, pa_um, ircmt) and scion | placed objects | open |
| **Directory level** | | | |
| LR08 | SC4Advisors, SC4Disasters (43 files) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR09 | SC4Audio, SCLua, S3DLib (29) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR10 | SC4Networks (38) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR11 | SC4Automata (32) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR12 | SC4Effects, SC4Res (42) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR13 | SC4Lib (43) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR14 | SC4Sim (46) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR15 | SC4UI (45) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR16 | SC4000App, all three blocks (80) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR17 | GZWin (35) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR18 | Rizzo, GZWWW, Gonzo (44) | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR19 | Graphic libraries | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR20 | Sound libraries and EASnd | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| LR21 | Persist, Net, Game, Tools, Gimex | Mac pairs, link order | list ready: `work/libmap/sources.tsv` |
| **Individual files** | | | |
| LR22 | Files of SC4Advisors, SC4Disasters, SC4Networks, SC4Audio (direct content pairs only) | Mac pairs | list ready: `work/libmap/sources.tsv` |
| LR23 | Files of GZLua5 | Mac pairs, placed objects | list ready: `work/libmap/sources.tsv` |
| LR24 | Files of the other libraries | Mac pairs | list ready: `work/libmap/sources.tsv`; 1,607 sources without a file, half of them in GZDraw |
| LR25 | Interpolated functions, marked as guesses, in a generated table | link order | open |
| **More evidence** | | | |
| LR26 | Ask for the raw Mac symbol and file list, unpaired symbols included, and how it was extracted ([issue #169](https://github.com/ploppable-llama/SimCity4-Decomp/issues/169)) | - | done (1 Jan 2027, alfrothull) |
| LR32 | Files for the 330 addresses that only the independent pairing has (21 of them were wrong and are taken out, see `more_pairs.tsv`); look at the 70 where it disagrees with interpolation | attached lists, issue #169 | done, see above; 00896D2F is open |
| LR33 | Shared headers at their Mac paths (`Interface/` first) | `mac64_tree.tsv` | open |
| LR27 | Check the `external/` material for file or library information | - | open |
| **Unassigned areas** | | | |
| LR28 | 0x8480C0-0x864A90: which library or libraries | - | very likely GZDraw, see above |
| LR29 | Where the EA MAD decoder belongs: own library or GZDraw | - | open |
| LR30 | Why SC4000App has three blocks (the Mac tree has one `SC4000App/source` folder, no subfolders) | - | open |
| LR31 | The other game and framework functions with no assignment | - | open |
