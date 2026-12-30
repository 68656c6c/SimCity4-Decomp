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
`.local/sweep/stl_census.tsv`; a run can be stopped and continued. `--limit N --spread` takes a sample over all
folders. `census plan` writes the list to `.local/sweep/stl/census.txt`.

`census show` is the report for the decision. For each set-up:

- how many sources are EQUAL, DIFFERENT, UNDECIDED and ERROR;
- the DIFFERENT ones by set and by folder;
- the same by original source file: how many original files have only DIFFERENT sources, only EQUAL ones, or both;
- template instances (names from `reconstruction/place/src/<stem>.map`) that a source staying `plain` and an
  integrated source that a pending file needs under the set-up would both emit, and the instances that DIFFERENT
  sources emit at all. One name with two bodies is the link risk of a per-file rule.

How to read it:

- nearly all EQUAL: the build was configured that way; the set-up can be the rule for every file.
- a split by original source file: some files had it and others not; the rule is per file, and the listed instances
  are its link risk.
- mostly DIFFERENT: the build did not have this set-up; the pending matches that need it have another cause.

## mathclass: texts of the vector classes

`cS3DVector3`, `cS3DMatrix3` and `cS3DTransform` have no shared header. Each source carries its own text, and how the
inline operators are written decides the float code of a near miss. For a draft that defines one of the three, each
variant puts another text in its place, under the draft's name for the type: first the texts of integrated functions
from the same original source file (at most `--cap` per type), then the `--top` (5) most common ones. One type changes
per variant. A text that lacks a member the draft uses ends as ERROR.

This is the harness only: nothing has been run, and no text is known to be better than another.

## Plan sizes, 30 December 2026

Open game functions with a draft: 210.

| Sweep | Functions | Variants | Notes |
|---|---|---|---|
| bodies | 115 | 502 (678 without the cap) | 281 bodies: 38 `name`, 170 `tagged`, 73 `unknown`; 78 variants graded, 424 written only; 26 callees left out |
| stl | 118 | 354 | 3 per draft |
| mathclass | 57 | 663 | cS3DVector3 385, cS3DMatrix3 128, cS3DTransform 150; 157 from the same original file |
| stl census | 4,262 sources | 3 comparisons each | |

Class texts in the integrated sources: cS3DVector3 484 definitions in 329 texts, cS3DMatrix3 104 in 60, cS3DTransform
130 in 104 (comments, blanks and address suffixes apart). Set-ups in `submissions/`: `proxy` 5 files, `proxy_hooks` 6
(2 of them without the `using` line).

None of this has been compiled: the numbers count what `plan` generates, not what works.
