# Original files, headers and signatures

Tools that need no reader. All only propose: the object check and the full build decide.
One more, for the rules whose fix is mechanical (tool markers, falsely named padding, unused declarations), is in
[`struct-tidy.md`](struct-tidy.md).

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
- **What a caller could see.** Packets carry a `## callee visibility` section (`tools/callees.py`): per direct callee,
  the same original file and a lower address (its body stood above the caller), inline in a header, or another file.
  Of the callees of the 210 open game functions on 30 December: 108 in the same file above, 1 below, 180 in a header,
  183 in another file, 623 without a pairing. `SC4_CALLEE_LINES=0` turns it off.
- **Types.** `params` compares the parameter list of each placed function with the original one: *count* (another number of
  parameters), *kind* (pointer, integer, float or object differ), *type* (same kind, another type, mostly a private or generated
  type where the original names the real one). On 30 December: 4,768 the same, 2,651 type, 1,240 kind, 922 count, of 10,670;
  after three artefacts of the comparison were removed (plain `unsigned`, `this` of a `__fastcall` stand-in, `__declspec(...)`)
  on the older tree of the test branch: 5,167 the same, 2,820 type, 897 kind, 661 count, of 10,634 (since then a free `__fastcall` function standing in for a member is reported as `stand-in`, never as the same, and
  placeholder types as unknown). A spot-check of 20 rows
  before that found 4 real disagreements, 6 wrong pairings and 10 artefacts: read a row against the assembly before acting on it.
  A *kind* or *count* row is worth a look before anything else: either our draft is wrong in a way the bytes do not show
  (an `int` that is a pointer), or the pairing is.

  Two more artefacts were removed after a tester's run on commit 699a2afe, which gave 4,870 the same, 2,787 type, 1,356 unknown,
  864 kind, 657 count and 100 stand-in of 10,634. `(anonymous namespace)::cX::Parse(char const*, long)` was read as the parameter
  list `anonymous namespace`: the list is now the bracket group that follows the function name, not a scope that `::` follows,
  not a group inside template arguments and not the `()` or `<` of an operator's name (96 rows, none of which could come out
  the same). And an enum against an integer is *type*, not *kind*: the value is passed the same way. The Mac symbols hold no
  types, so an enum is known by its name only: `enum X` in ours, or a by-value type named like the original's enums
  (`eNetworkType`, `tPathType`, `EQueryType`, and names that end in `Type`, `Mode`, `State`, `Style`, `Flag`, `Flags`); 166 rows.
  The figures now: **4,885 the same, 3,024 type, 1,356 unknown, 689 kind, 580 count, 100 stand-in, of 10,634.**

  **Do not trust a *count* row before you have looked at `ret n`.** The tester read 10 random *kind* and 10 random *count* rows
  against the assembly. Of the *kind* rows 6 were real differences, 1 a wrong pairing and 3 artefacts (the two above). Of the
  *count* rows only 2 were real; 6 were wrong or doubtful pairings and 2 artefacts (the anonymous namespace). A member function
  pops its stack parameters itself, so `ret n` at its end gives their number (n / 4 when each takes one slot; no `ret n` and
  a plain `ret` means none): where that fits ours and not the original, the pairing is the suspect, not our draft. Examples from
  the sample: 0093A035 ends in `ret 8` and is the code of a QueryInterface, 00938419 and 00874B04 end in `ret 4` and are paired
  with `Pause()` and `Shutdown()`, 006457E0 ends in `ret 0x20` (eight parameters) against one in the original.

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

A header may write the head of a class once per branch of a conditional and the body once (`gzcom.h` does, for `cIGZUnknown`:
`class __declspec(novtable) cIGZUnknown` under `#ifdef GZ_UNKNOWN_NOVTABLE`, `class cIGZUnknown` otherwise). Such a type counts
as the header's when every branch holds only the head of one and the same name. Until this was read, a private `cIGZUnknown`
stayed in the source next to the header's (C2011). Now it goes with the others, under the same conditions. With it, for
`cRZString.h`, 104 of the 705 sources lose their private `cIGZUnknown` as well, and 170 sources that define `cIGZUnknown` and no
type of the string headers are listed as "defines no type of this header itself, only of gzcom.h". The header gives the form
without `novtable` unless the source defines `GZ_UNKNOWN_NOVTABLE` before the include; `adopt` does not add that line, so a source
whose copy had `novtable` may come back DIFFERENT where it came back as an error before. The object check decides.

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

### Copies under an address-suffixed name: `--rename-suffixed`

    ./sc4 struct adopt plan cRZString.h --rename-suffixed
    ./sc4 struct adopt run cRZString.h --rename-suffixed [--new-names]

The integrator's uniqify step (`work/gx/uniqify.py`) gives every type, free function and global a match file defines a `_<address>`
suffix. Of the 81,428 type definitions the scanner finds below `reconstruction/src`, 53,624 (66%) carry one. Without the flag
`adopt` leaves such a copy alone, because every use would have to be renamed with it. With the flag it does that first:

- A name counts when the file **defines** it as a type (`class cRZString_0067C510 { ... };`), has the shape `<type>_<8 hex
  digits>`, and the header (or one it includes) defines `<type>`. A name the file only declares (`class cIGZString_0067C510;`)
  goes along when it carries the suffix of one that counts; otherwise it stays as it is.
- Every token `cRZString_0067C510` becomes `cRZString`: whole tokens only, in the code and in comments (a comment that names
  the old type would point at nothing afterwards). In `// @place` lines the name inside a linker name is renamed too
  (`PAVcRZString_0067C510@@` becomes `PAVcRZString@@`), as uniqify did the other way round. String and character literals
  are not touched: they are bytes of the object. `plan` says how many sources have the name in a string.
- A linker name of MSVC says with a letter before the name what a type is: `U` struct, `V` class, `T` union. Where the private
  copy has another keyword than the header (`struct cRZString_00480400`, and `class cRZString` in the header), that letter
  becomes the header's, in `// @place` lines and only directly before the renamed name: `UcRZString_00480400@@` becomes
  `VcRZString@@`, while `U?$pair@...` and the letters of other types stay. `??U` and `??_U` before the name are operators
  of the class and stay. Where both sides have the same keyword, no letter is touched.
- Then the ordinary rewrite follows, with all its own reasons not to (namespace, `#if`, defined twice, own members).

Not renamed, and so not taken, with the reason in `plan`:

| reason in `plan` | when |
|---|---|
| the file also uses the bare name | a token `cRZString` stands in the code next to `cRZString_0067C510`: it may mean another type |
| the bare name would collide with what the file declares itself | the file has its own type, function, variable or macro `cRZString` |
| two suffixed names of one type | `cRZString_0067C510` and `cRZString_00401000` in one file, defined or only used: they may differ |
| the suffixed name stands in a #define (or another preprocessor line) | the token is in a directive; a macro's text is not followed |
| a macro may paste the suffixed name together | a `##` macro holds a piece the name starts or ends with |
| a @place line where the name cannot be told from a longer one | `VcStr_00401000@` could be `V` + the type, or a type `VcStr_00401000` the file also has |
| the header has another kind of type, and linker names have no letter to exchange | the copy is a struct, class or union and the header's type an enum, or the reverse: only `U`, `V` and `T` are exchanged |
| a @place line needs another letter and names a type by a back reference | `U1@` in such a line is "the struct whose name stood before, number 1": it may be the renamed type, and which name a number means is not worked out |

Names of another shape (`cRZString_0067C510_b`, two suffixes) keep the old reason.

**What the rename changes that the object check has to judge.** A function that takes such a type has the type in its linker
name, so the rename gives it another one. The object check reports that as names that are new for their address; `adopt run`
then logs the source as `EQUAL, NEW NAMES` and does **not** write it. With `--new-names` it is written, the new names of
everything kept in one run must agree (one name, one address: otherwise the later source is `DIFFERENT`), and `./sc4 struct
register` and a full build have to follow before the next run or a commit. An inline member that two sources define
differently under what is now one name would link to one copy without a message; the agreement of names catches it when both
are out of line at different addresses, the full build catches the rest. Expect most renamed sources to need `--new-names`.

`reconstruction/decompiled.txt` holds the suffixed linker name as well (for 0x00480400, the line of
`?_M_new_node@?$hashtable@U?$pair@$$CBIUcRZString_00480400@@...`). `adopt` does not write that file: after a run that kept
renamed sources, `./sc4 struct register` has to follow, so that the table has the names the objects now have, and then the
full build.

None of this has been compiled: there was no build container where it was written. The tests use a stand-in for the object
check. The first real run should be a small one (`--limit 20 --spread`), read as a diff, before `--new-names` is used at all.

Measured with `plan` on 30 December (read-only), sources that can be tried without and with the flag:

| header | without | with | more |
|---|---|---|---|
| `cRZString.h` | 706 | 755 | 49 |
| `models/RZString.h` | 744 | 794 | 50 |
| `cIGZString.h` | 415 | 426 | 11 |
| `models/GZWinCore.h` | 480 | 491 | 11 |
| `cGZWin.h` | 60 | 69 | 9 |
| `cIGZBuffer.h` | 76 | 85 | 9 |
| `models/RZVariant.h` | 332 | 340 | 8 |
| the other 31 headers together | 2,602 | 2,698 | 96 |
| all 38 headers that define a type (a source counts once per header) | 5,415 | 5,658 | 243 |
| distinct sources | 1,709 | 1,779 | 70 |

Since `cIGZUnknown` of `gzcom.h` is read as a type and the letters follow the header, the first three rows read: `cRZString.h`
705, 751, 46; `models/RZString.h` 743, 790, 47; `cIGZString.h` 414, 426, 12 (the other four rows are as they were; the sums
were not taken again). One source of `cRZString.h` has its `cIGZUnknown` under a suffixed name and now needs the flag. Of the
50 sources of `cRZString.h` that need a rename, 14 get another letter in a `@place` line and 4 are refused for a back reference.

25 more were refused by the rules above (12 two suffixed names, 11 collisions with a bare name, 2 in a `#define`). The gain is
small for a reason: uniqify keeps names that come from include headers, so the types the shared headers already cover are
mostly *not* suffixed. The suffixed copies are of types that have no header yet. The flag pays with the next section.

### Which types deserve a header next: `adopt candidates`

    ./sc4 struct adopt candidates [--min N] [--share S] [--top N] [--folder game/] [--write DIR] [--json]

Reads every source (about 10 s), changes nothing. For every type name that no header below `reconstruction/include` defines it
compares the private copies after taking away address suffixes (of every name in the definition), comments and whitespace,
and lists the names whose copies mostly agree: copies, different bodies, copies with the most common body, its share.
`--min` is the least number of copies (2), `--share` the least share of the most common body (0.5), `--top` the lines printed.

On 30 December: 75,766 definitions of 33,531 names have no shared header; 7,699 names have two copies or more (49,934
definitions), and 21,055 of those equal the most common body of their name. With the defaults 5,385 names are listed, holding
20,719 agreeing copies; the first 200 hold 8,872, the first 1,000 hold 13,745. (An earlier count with a plain pattern, which saw
only `struct`/`class`/`union` at the start of a line, gave 16,700 agreeing copies of 41,530.) 1,972 names have copies that are all
the same (7,953 definitions). The top of the list is generator scaffolding (`V0` to `V5`, `Idx`, `Surf`, `W_prmw`: about 470
copies each), which a header removes cheaply but which the style rules want gone altogether; real classes start below it
(`cIGZAllocatorService` 62 of 95, `cIGZFont` 59 of 104).

`--write DIR` writes the most common body of each printed name to `DIR/<name>.h`: the text of its first source in path order,
comments kept, suffixes taken off, with a comment that says how many copies agree, where it came from and which other types
it names (`// uses:`: those that are listed or have a header). A line `// Types that have to come from elsewhere:` names
everything the body uses and does not declare itself: types, the template a specialisation belongs to
(`template <> struct Fill<0> {};` needs `Fill`), typedefs such as `uint32_t`, functions and macros an inline member calls.
The list comes from reading the tokens, not from a compiler, so it can miss a name or hold one too many. Of the first 20
drafts, 2 have such a line (`AllocHold.h`, `Fill.h`), of the first 300, 218.
It refuses a DIR below `reconstruction/include`. A draft is not a header of the build: it was never
compiled and declares nothing it uses. The way from a draft to a header is a person's: put it into `reconstruction/include`
with what it needs, commit, then `adopt run <name>.h --rename-suffixed`; the object check says source by source whether the
shared form holds. Equal text of two copies is no proof that the two were one type in the original; a generic name (`Node`,
`Entry`) may be two types that happen to look alike. The original-files table above is the evidence for that question.

### Proposal: suffix only where names clash (not implemented)

Uniqify suffixes everything a match file defines, whether or not the name would clash. That is why two thirds of all type
definitions are private copies under a name nobody else can use, and why every later sharing needs a rename. A narrower rule
would keep most of the protection:

1. Before integrating a file, collect what it would give the linker under bare names: its out-of-line functions and data, and
   for each type the external symbols that carry the type's name (members defined out of line, inline members and
   constructors that are emitted, vtables, and functions that take the type).
2. Compare with the tree. A name **nobody else has** stays bare. A type whose definition **equals** one already in the tree
   under that name (the normal form of `adopt candidates`: suffixes, comments and whitespace aside) stays bare too: it is the
   same type, and a candidate for a header. Only a name whose symbols meet a **different** definition gets the suffix.
3. Free functions and globals keep the blanket suffix: they clash by name alone (LNK2005), and nothing is gained by sharing them.

The risk is the reason the blanket rule exists, in a quieter form. Two files with a different `struct Node` under the one bare
name break the one-definition rule. For out-of-line functions the linker says so (LNK2005). For **inline** members and
compiler-made functions it does not: each object carries its copy as a COMDAT, the linker keeps one and drops the others
without a message, and the function that needed the dropped body now runs the other one. Nothing fails at compile or link
time; the full build shows a byte difference somewhere, and finding the file costs a bisect, the cost uniqify was written to
avoid. Step 2 is what keeps this rare (equal text gives equal inline bodies, as far as the flags of the two files agree), and
the comparison must therefore cover the whole definition with its inline bodies, never the layout alone. Two more limits:
the comparison sees text, so a member type that is itself two different types under one name passes unless types are
compared down to the names they use; and files compiled with different flags can emit different bodies from equal text.

This would be a change to `work/gx/uniqify.py` and its callers, and it is not made here. It should be tried on one batch of
new files with a full build after it, and the number of bisects counted against the blanket rule, before it replaces it.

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

## One header for an interface in place of its private copies: `./sc4 ifaces`

A pure interface (`cIGZWin`, `cISC4City`) is declared again in every source that calls it: the slots that source uses, and fillers
for the rest. The copies differ as text although they describe one vtable, so nothing can replace them one for one.
`work/gx/classtables/interfaces.tsv` has that vtable for 244 interfaces (slot, method, argument types, return type, from the public
gzcom-dll headers, LGPL-2.1). `./sc4 ifaces` writes one candidate header per interface from it and checks the candidate against every
private copy.

    ./sc4 ifaces plan [NAME ...] [--out F.tsv]     per interface: copies, copies that fit, kinds of conflict; changes nothing
    ./sc4 ifaces show cISC4Lot                     the candidate, and what each copy says against it
    ./sc4 ifaces write .local/ifaces               candidates of the interfaces whose copies fit, never into reconstruction/
    ./sc4 ifaces plan --program                    also what each slot pops in work/reference.exe

**Nothing here was compiled.** A candidate is a proposal. The next step is the owner's: read a header against its copies
(`show`), place it in `reconstruction/include`, then run `./sc4 struct adopt run <header>`, which keeps it only in the sources
whose object stays equal. `write` refuses any folder inside `reconstruction/`.

How a candidate is made:

- Slots in table order. cl lays a group of overloads out in reverse, so each group is written in reverse; the candidate is then
  read back with the scanner that `./sc4 struct check` uses (`tools/structwork/vslots.py`) and must come out in table order, else
  it is `unsound` and never written. Each line carries its slot as a comment.
- Names and types from the table. Parameter names from the copies that declare the slot with the same types.
- A return type the copies contradict is written as the copies have it. The table had `int32_t GetError()` for slot 18 of
  `cIGZIStream`; the program tests the result as a `bool` (`neg al` after the call at 004124DA), and a header written from the
  table changed code that matched. The rule: at least 3 copies declare the slot under the table's name, and at least two
  thirds of those give one and the same type that is not the table's (`int` and `int32_t` count as one). `void Name()` where the
  table has arguments only holds the slot and is no vote. `plan` and `show` list each such slot (`ret-table:N` in the row, one
  line per slot), and the header says it on the line:
  `virtual bool GetError();	// slot 18; bool in 59 of 62 private copies, the table has int32_t`.
  The table itself is not changed. On the tree of commit 699a2afe: 297 slots in 80 interfaces. `void` against another type in the table counts only when every
  copy that names the slot says it; in 121 of the 297 the copies have `void`. That is still the weaker half: a source that drops the
  result can declare `void` for any return type and compile to the same bytes, so many copies agreeing on `void` say less than
  many agreeing on `bool`. A class that implements the slot decides it (its override must have the same type, error C2555
  otherwise, as with `SetUserData`); read those lines against an implementation before placing the header.
- A slot the table lacks (it left out 93 whose arguments do not fit the program): the declaration of the copies when all that
  name it agree, else a place holder named after the offset (`vfn_0x30`).
- No `= 0` unless `--pure`. AGENTS.md has a class avoid pure virtuals because they reference `__purecall`; the reviewed headers in
  `reconstruction/include` do use `= 0`, and 1,929 of the private copies do. Which form keeps the objects equal is for
  `adopt run` to find out: it can differ per source (a source that constructs an implementation needs the form its copy had).
- Classes used by pointer or reference are declared in front. Other types (enums, `SC4Percentage`, `SC4Rect<int>`, a class by value)
  are listed in a comment: the header does not compile until they come from somewhere. 108 of the 163 candidates have such a line.
- Written flat on `cIGZUnknown`. Where the whole table of another interface is the start of this one, a comment says so
  (`cIGZMessage2Standard` starts like `cIGZMessage2`): whether to derive is the reviewer's call.

How a copy is compared: it is laid out with its bases as cl would, then slot by slot. `longer` (more slots than the table),
`shift` (its names stand N slots off, all by the same N), `moved`, `overload` (the overloads of a name in another order) and
`bytes` (the arguments take another number of bytes, which is what `ret N` pops) are conflicts of layout: either the copy or
the table is wrong. `invented` is a name the table does not have; the layout may fit, but a source that calls it needs the
name changed before the header can replace its copy. Other types of the same size, another return type, `const` and `= 0` are
counted and not held against a copy. `void Name()` only holds a slot and says nothing about arguments.

On 30 December 2026 (commit 54155728 plus this tool):

| | |
|---|---|
| interfaces in the table | 244; 201 have private copies, 6,037 copies in all |
| every slot in the table | 192 of the 201 (5,465 copies) |
| named slots of the copies | 46,945 agree with the table, 1,945 differ |
| copies | 6,015 readable; 5,672 without a conflict of layout; 5,299 of those without an invented name |
| interfaces | 116 without a conflict in any copy, 65 more with at least 80% of the copies consistent, 20 below |
| findings, by copy | invented 469, longer 194, shift 114, overload 37, moved 22, bytes 15, unread 22 |
| candidates | 163 written at 80%; 20 have a shared header already; 20 below 80%; 41 without a copy to check against |

A check of the method itself: the 20 interfaces that already have a reviewed header were compared with it as with a copy. 18 fit.
`cIGZVariant.h` has 128 slots where the table has 127, and `cIGZCursor.h` calls slot 9 `LoadCursor` where the table has
`LoadCursorA` (a Windows macro in the public header, most likely). The table also has `cIGZString::Append` return a pointer where
the reviewed header returns a reference: same bytes, another type, and the reason every candidate needs a reader.

What the conflicts are, where looked at: most `longer` copies describe a derived interface under the name of its base (19 copies
of `cIGZMessage2` have the 16 to 33 slots of the message classes derived from it); `cIGZWinGrid` (22 of 63 copies fit) and
`cIGZPersistDBSerialRecord` (34 of 53) are where the table and the copies really disagree, and where a reader should start.
Outside this tool's reach: 1,707 more `cI...` names (4,724 definitions) are in no table; most are names a draft made up.

Two things the table gets wrong by construction, confirmed against the program by the tester:

- **The deleting destructor at the end is left out for some interfaces.** `cIGZVariant` has 127 slots in the table and 128 in
  the reviewed header, and the header is right: the vtable of `cRZVariant` at 00ACECD0 ends at 00ACEECC, slot 127, with the
  deleting destructor 009166F0. A candidate written from such a table is one slot short, which no caller notices and every
  implementing class does. Check the last slot of an implementation's vtable before placing a header.
- **Some names are linker names that a `windows.h` macro changed.** The table has `LoadCursorA` for slot 9 of `cIGZCursor`,
  and so do the Mac symbols (`cRZCursor::LoadCursorA(cIGZString const&)`): the source said `LoadCursor`, and the macro of
  `windows.h` renamed it wherever that header was included. The same can hold for any method named like a Win32 function with
  A and W forms (`LoadCursor`, `DrawText`, `GetObject`, `SendMessage`, `CreateWindow`). The name in the source is the one
  without the letter; which linker name our build gives depends on whether the source includes `windows.h` before the header.

Limits: a candidate is as right as the table (its README gives the checks it passed); the comparison sees declarations, not
the calls a source makes; a copy that fits can still fail in `adopt run` (another parameter type that does not convert, an
inline member that changes what cl does in a caller); class or struct, which the linker names of other functions depend on,
is not known for the types declared in front.

