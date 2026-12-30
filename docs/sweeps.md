# Sweeps: variants of open drafts without a reader

Some of the things that separate a draft from its original can be tried by a program: put a callee's body in the file,
compile under another STLport set-up, exchange the text of a vector class. `./sc4 sweep` generates those variants, grades each
one the way `./sc4 check` does, and keeps a list. It costs compile time and no model tokens.

    ./sc4 sweep <kind> plan [VA ...] [--limit N]     what would be tried; changes nothing
    ./sc4 sweep <kind> run  [VA ...] [--limit N]     write the variants, grade them, record every result
    ./sc4 sweep <kind> show                          what the runs so far found

Kinds: `bodies`, `stl`, `mathclass`. Without VAs a sweep takes the open game functions (status near, draft or rough in
`work/fndb.tsv`) that have a draft; `--region framework|library|all` takes others. Code: `tools/sweep.py`, tests:
`python tests/test_sweep.py`.

## What a run writes

- `.local/sweep/<kind>/<VA>/<VA>_<variant>.cpp`: one complete file per variant, and `<VA>_<kind>_base.cpp`, the draft
  as it is.
- `.local/sweep/<kind>.tsv`: one row per variant: time, VA, variant, verdict, rel before, rel after, key, detail.

Nothing else. The draft, `dec/`, `submissions/` and `reconstruction/` are not touched, and a sweep never submits. A
variant that was tried with the same text is not tried again (`--retry` does).

The draft is graded first, in the same run, and `rel before` is that number, not the one in `fndb.tsv`. Grading is
`sc4.grade(path)`, the function behind `./sc4 check`: `tools/var.py status`, `tools/dec.sh`, the build container.

## What a result means

| Verdict | Meaning |
|---|---|
| MATCH | the function compiled to the original's bytes in this variant |
| BETTER, SAME, WORSE | its rel against the draft's, from one compile each |
| ERROR | the variant does not compile, or the function is not in its object; the detail has the first line |
| BODY-DIFF | `bodies` only: a pasted callee did not come out as the original's bytes, so the row says nothing about the caller |
| UNBOUND | `bodies` only: written, not graded (see below) |

A row is a suggestion. BETTER is a lower number from a generated file, nothing more: the variant can be wrong code, can
hold more than the function needs, and has not been through the checks of `submit`. Someone reads the file, runs
`./sc4 check` on it, cuts it down to what the function needs and files it with `./sc4 submit` (with `--merge` when it
needs an integrated function beside it). SAME and WORSE are worth a line in the function's note: they are negative
results that the next worker need not repeat.

What a result does **not** mean: that the original was written that way. A set-up or a class text that lowers rel on
one function is evidence only together with what it does to the functions that already match.

## bodies: callee bodies the original could see

cl 13.10 keeps registers alive across a call, and drops stores, when it has compiled the callee earlier in the same
file (`work/gx/TECHNIQUES.md`, "same-file callee register knowledge"). The notes report one form that works: the
callee's real body above the caller, marked `__declspec(noinline)`; as plain code cl usually expands it, which the
original did not do.

For every open function the sweep takes the callees (`callees` in `fndb.tsv`) that are integrated, are not already in
the draft, and that the original could have seen: the same original source file according to `work/gx/origfiles.tsv`
(`./sc4 origfiles`), or at most `--distance` bytes away (hexadecimal, default 8000). A variant holds the integrated
source of the callee after the draft's opening lines: the whole source with its types and helpers, without its other
placed functions, the callee marked noinline. First one body per variant, then pairs, at most `--cap` (12) per
function; `--plain` adds the unmarked form. The body is never rewritten and never a stand-in.

A body acts on the caller only when the caller's call names that very function. Drafts and integrated sources were
written apart, so they mostly do not: the draft declares `~cRZSysServPtrGame();   // 0x004495C0` and the integrated
source calls the same code `G118_S_004495C0::F`. `plan` says what is known about each body:

- `name`: the draft calls a function of the same class and name. The draft's own copy of every type that the pasted
  source defines is taken out, so the call reaches the pasted body, and the variant is graded.
- `tagged`: the draft marks a declaration with the callee's address (a comment or a name). A person has to join the
  two classes; the tool does not guess.
- `unknown`: nothing in the draft points at the callee.

Variants without a `name` body are written, as a file to start from, and recorded as UNBOUND. They are not graded: a
grade would read as "visible body tried, no effect" and mean nothing.

After grading, each pasted body must itself be MATCH or TAKEN in the variant (TAKEN: the original's bytes, at an
address that is already integrated). Leaving out a neighbour can change a body; then the verdict is BODY-DIFF.

Left out, with the reason in `plan`: a callee compiled with other flags than the draft, and a callee that is not a
`code_seg` block of its source (a template instance or a function bound by a `// @place` hint).

## stl: the STLport set-up

Several pending matches need `_STLP_DONT_USE_NESTED_TCLASS_THROUGHT_TPARAM`, some of them also an allocator that calls
`RZSTLAlloc` and `RZSTLFree` directly. No integrated source has either. Whether the original build had them is an open
decision of the owner (issue 102). The four set-ups, as the notes of 005C3140 name them:

| Name | Lines before the first include |
|---|---|
| `plain` | none (every integrated source) |
| `proxy` | `#define _STLP_DONT_USE_NESTED_TCLASS_THROUGHT_TPARAM 1` |
| `hooks` | `#include <stl/_new.h>`, the `using` line, `#define __stl_new RZSTLAlloc`, `#define __stl_delete RZSTLFree` |
| `proxy_hooks` | both |

For every open draft that includes an STL header there is one variant per set-up it does not have. `plan` also lists
the set-ups found in `submissions/`. A draft with an allocator class of its own can need more than these lines
(`__stl_alloc_rebind`); such a variant ends as ERROR.

### The census

    ./sc4 sweep stl census plan                     the integrated sources that include an STL header
    ./sc4 sweep stl census run proxy [--limit N] [--spread] [--batch 40] [--jobs 2]
    ./sc4 sweep stl census show

`census run` compares every such source with itself under the other set-up, using the object check of
`./sc4 struct check` (HEAD against a text that is not written to the tree). Results go to
`.local/sweep/stl_census.tsv` (time, set-up, source, verdict, detail, effect); a run can be stopped and continued. `--limit N --spread` takes a sample over all
folders. `census plan` writes the list to `.local/sweep/stl/census.txt`.

Every compared source falls in one class:

| Class | Meaning |
|---|---|
| no effect | verdict EQUAL, and the code of every function that the object has under both set-ups is the same: size, bytes, relocations and the names they point at. At most the set of out-of-line instances changed. |
| EQUAL with an effect | verdict EQUAL, and the code of at least one such function differs (an unused copy, or a call that goes to another name for the same address) |
| DIFFERENT | something the build links differs: functions that match today would break under the set-up |
| UNDECIDED, ERROR | nothing differs but something could not be compared; the source does not compile under the set-up |

The effect is read by `structwork.objeq.code_effect` from the two objects of the check, before they are removed: all
code sections of both, linked or not, paired by COMDAT name (or section name). A function that only one side has is not
counted. Rows written before the effect was recorded have no sixth field; `census show` counts them as
"EQUAL, effect not recorded" and leaves them out of the reading (`census run <set-up> --retry` compares them again).

`census show` is the report for the decision. For each set-up:

- how many sources are in each class;
- the reading, drawn only from the sources where the set-up has an effect (EQUAL with an effect, and DIFFERENT);
- the DIFFERENT ones by set and by folder;
- the same by original source file: how many original files have only DIFFERENT sources, only sources that are EQUAL
  with an effect, or both;
- template instances (names from `reconstruction/place/src/<stem>.map`) that a source staying `plain` and an
  integrated source that a pending file needs under the set-up would both emit, and the instances that DIFFERENT
  sources emit at all. One name with two bodies is the link risk of a per-file rule.

How to read it:

- EQUAL is never proof that the build had the set-up. The plain source gives the same linked bytes, so EQUAL only says
  that the set-up does no harm in that source. "Nearly all EQUAL" decides nothing.
- no effect: the set-up does not reach the code of the source at all. Such a source says nothing and is not read. A
  tester's comparison of 200 sources per set-up (issue 1) found the objects' code sections identical in 60 (hooks) and
  46 (proxy); the census itself has not been run again since it records the effect.
- EQUAL with an effect: the set-up reaches code of the source and every linked byte stays. The set-up could be applied
  there; no more than that.
- DIFFERENT: functions that match today and would break under the set-up. For these the build did not have it. They
  are the only sources that decide anything.
- DIFFERENT split by original source file: a rule per file is possible only for files without a DIFFERENT source, and
  the listed instances are its link risk.
- UNDECIDED, ERROR and rows whose effect was not recorded count for nothing either way.

## mathclass: texts of the vector classes

`cS3DVector3`, `cS3DMatrix3` and `cS3DTransform` have no shared header. Each source carries its own text, and how the
inline operators are written decides the float code of a near miss. For a draft that defines one of the three, each
variant puts another text in its place, under the draft's name for the type: first the texts of integrated functions
from the same original source file (at most `--cap` per type), then the `--top` (5) most common ones. One type changes
per variant.

The declarations of its source that a text refers to come along and stand right above the text: globals
(`g_unsetComponent_...`, `DAT_...`), typedefs, `#define`s, other types, prototypes and inline helper functions, and what
those need in turn. Only what stands above the class in its source counts, what the draft declares under the same name
is not repeated, and a name that is a member of the class itself is not looked up. A global of the swapped type gets the
type announced first (`struct cS3DVector3;`). The variant's `with` field lists what came along.

`plan` leaves out, and counts with the reason, a text the draft cannot compile with, as far as names show it:

| Reason | Found by |
|---|---|
| lacks a member the draft uses | `v.name` or `p->name` where `v` or `p` is declared with the type in the same function or class, or `Type::name`; the name occurs nowhere in the text |
| lacks a member the draft reaches and no other type of its file declares | a member of the draft's own text that the draft writes only after `.` or `->`; a type from a header could still have it |
| lacks a constructor the draft uses | `Type(a, b, c)`, `Type v(a, b);` or `Type v;` with a number of arguments that no constructor of the text takes (one argument always passes) |
| lacks an operator the draft uses | an operator of the draft's own text, applied to a variable declared with the type, that the text does not define (and no conversion operator, no operator outside the class) |

A text with a base class is never left out. What names do not show still ends as ERROR.

A text that only declares a constructor or method which the draft's own text defines in the class changes what the
compiler can expand in the function: the function is then no longer the same code, and a lower rel can be wrong code
(004BEB70: the default constructor of `cS3DVector3` only declared, so the caller no longer stores the global). Such a
variant carries the note "changes what is inline: read against the assembly" and the list `declared_only`: `plan` marks
it with `*`, its result row begins with the note, and `show` prints `BETTER (changes what is inline: read against the
assembly)` instead of a plain BETTER and counts these apart.

This is the harness only: nothing has been run, and no text is known to be better than another.

## Plan sizes, 30 December 2026

Open game functions with a draft: 210.

| Sweep | Functions | Variants | Notes |
|---|---|---|---|
| bodies | 115 | 502 (678 without the cap) | 281 bodies: 38 `name`, 170 `tagged`, 73 `unknown`; 78 variants graded, 424 written only; 26 callees left out |
| stl | 118 | 354 | 3 per draft |
| mathclass | 37 | 160 | cS3DVector3 125, cS3DMatrix3 22, cS3DTransform 13; 46 from the same original file. 503 texts left out for 57 functions: 347 lack a member the draft uses, 86 a member it reaches, 51 a constructor, 19 an operator. 57 variants carry declarations of their source; 2 change what is inline |
| stl census | 4,262 sources | 3 comparisons each | |

Class texts in the integrated sources: cS3DVector3 484 definitions in 329 texts, cS3DMatrix3 104 in 60, cS3DTransform
130 in 104 (comments, blanks and address suffixes apart). Set-ups in `submissions/`: `proxy` 5 files, `proxy_hooks` 6
(2 of them without the `using` line).

None of this has been compiled: the numbers count what `plan` generates, not what works.
