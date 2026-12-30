# Original files, headers and signatures

Two tools that need no reader. Both only propose: the object check and the full build decide.

## What the Mac build says about a function: `./sc4 origfiles`

The Mac x86 executable has a debug map. It holds no types and no line numbers, but for every function:

- the **source file** it was compiled in (1,066 files, with the original folders: `RH_Merge/SC4000/SC4Sim/source/SC4Lot.cpp`);
- the **header** its code came from when it was written inline in one (`RH_Merge/SC4000/SC4Sim/h/SC4Lot.h`);
- its mangled name, and so the **types of its parameters** (not the return type, not the names).

`./sc4 origfiles build` joins this with the pairing of Windows and Mac functions (`work/gx/winmac.tsv`) and writes
`work/gx/origfiles.tsv`. On 30 December 2026: 11,525 paired functions, 10,902 with parameter types, 732 original source files,
1,252 functions from 215 headers.

    ./sc4 origfiles show 00502BC0        signature, original file, header, our file
    ./sc4 origfiles units                original files against ours
    ./sc4 origfiles headers              functions the original wrote inline, by header
    ./sc4 origfiles params --out F       our parameter lists against the original ones

What it is for:

- **File boundaries** (requirement 6 of `decompilation-levels.md`). 9,594 integrated functions that belong to 672 original files
  are in 6,833 of ours; 367 of those original files are spread over more than one of our folders. The table says which of our
  sources were one file, and what it was called.
- **Which helper lives in which header.** A function with a `header` was inline in the original. That is the evidence for moving
  its body into the class header, and it names the header.
- **Types.** `params` compares the parameter list of each placed function with the original one: *count* (another number of
  parameters), *kind* (pointer, integer, float or object differ), *type* (same kind, another type, mostly a private or generated
  type where the original names the real one). On 30 December: 4,768 the same, 2,651 type, 1,240 kind, 922 count, of 10,670;
  after three artefacts of the comparison were removed (plain `unsigned`, `this` of a `__fastcall` stand-in, `__declspec(...)`)
  on the older tree of the test branch: 5,167 the same, 2,820 type, 897 kind, 661 count, of 10,634 (since then a free `__fastcall` function standing in for a member is reported as `stand-in`, never as the same, and
  placeholder types as unknown). A spot-check of 20 rows
  before that found 4 real disagreements, 6 wrong pairings and 10 artefacts: read a row against the assembly before acting on it.
  A *kind* or *count* row is worth a look before anything else: either our draft is wrong in a way the bytes do not show
  (an `int` that is a pointer), or the pairing is.

Limits: a row is as right as its pairing (rates in `name-evidence.md`). The Mac build is another compiler, another standard
library and a later code state: library templates and destructors are not compared, a function inline there may be out of line
here, and a few signatures changed for the port. It is evidence, never an instruction, and never a reason to accept a form that
does not match.

## A shared header in place of private copies: `./sc4 struct adopt`

    ./sc4 struct adopt plan cRZString.h         what would be tried; changes nothing
    ./sc4 struct adopt run cRZString.h          rewrite, compare objects, keep EQUAL, put the rest back
    ./sc4 struct adopt show cRZString.h         verdicts and reasons of the runs so far
    ./sc4 struct adopt run cRZString.h --from-include models/RZString.h     also sources that include the older header

For every source that defines a type the header defines itself, the private definitions (also those of types from headers it
includes) are taken out and the include put where the first one stood. Every other line keeps its bytes, line ending included; a
blank line is dropped only where a definition went and one already stands before the gap.

`run` gives the rewritten text to the object check of `./sc4 struct check` (before: HEAD) without writing it, in batches. A source
is written only when its verdict is EQUAL and the file still holds the bytes the rewrite was made from. No other file is touched at
any time, so a run can be stopped or killed anywhere and leaves nothing to put back. Verdicts and the first difference go to
`.local/structural/adopt/<header>.tsv`, which is then the list of sources that need a person or a model, with the reason.

EQUAL is about one source's object. Two things it leaves open are not taken unless asked for: `--drop-members` (the private copy
declares members the header lacks; better add them to the header first) and `--new-names` (the rewrite gives an address a linker
name it did not have; the names kept in one run must agree, and `./sc4 struct register` and a full build have to follow). Comments
inside a removed definition go with it: read the diff. Kept sources are ordinary working-tree changes; `./sc4 struct verify` and a
full build stay the authority.

On 30 December `plan` found 760 sources for `cRZString.h` (41,449 lines of private definitions), 1,020 for `cGZWin.h` (57,362
lines), 433 for `cIGZString.h`, 181 for `cIGZWin.h`. How many stay EQUAL is not known before the run: a header with one more
inline member can change what cl does in a caller (0x0042C0E0 is such a case).

The same rewrite runs in `./sc4 submit`: a match that defines types a shared header has is compiled once more with the header, and
filed in that form when every listed function still matches (`// shared-headers:` line). Where the match is lost the private copy
stays and the submission says so (`// own-types:`), so nobody tries it again without a reason. Each `// own-types:` line gives the reason for one type. The same holds when the form with
the header matches but is not ready alone or fails the integrator's pre-check: the contributor's own form is filed and judged. `SC4_SHARED_HEADERS=0` turns it off.
Of the 48 files under `submissions/` on that day, 19 defined types that a shared header has.

### What `adopt run` does when things go wrong

- Not taken (`plan` says why): a definition that reaches across an `#if`/`#else`/`#endif` line or stands inside an `#if` block, a
  type defined more than once, a definition that starts in a preprocessor line, odd line ends.
- A fatal error in one source makes cl drop the sources after it in the same call. Those are compiled again without the one
  that stopped it, in halves when none can be blamed, and are never logged as tried. The same goes for an old side that did
  not compile, a file that changed under the run, and a name clash with a neighbour of the same batch. When not one unchanged
  source of a batch compiles, the run stops: that is the build, not the sources.
- `--limit N --spread` takes a fixed sample over all folders instead of the first N paths.

The submit hook is off unless `SC4_SHARED_HEADERS=1`, leaves files with an `SC4_SUPPORTS_` guard alone, and can never block a
submit: whatever goes wrong in it, the contributor's own file is submitted. Under `--dry-run` it still compiles its trials.
