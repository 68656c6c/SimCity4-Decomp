# `submit --merge` with two integrated sources: design, not built

`./sc4 submit --merge` files a match that needs the body of an integrated function in its own file. It takes
one integrated source. Six open functions (5,606 B) match byte for byte only with bodies from two:

| functions | bodies needed | integrated in |
|---|---|---|
| 00476160, 004761F0, 00476490 | 004756C0, 00475770 | `GM1071_004756C0_M.cpp`, `GM1070_00475770_M.cpp` |
| 00503030 | 004FD750, 00500680 | `GM96_004FD750_M.cpp`, `SUB12270125_00500680_M.cpp` |
| 0064E3E0 with 0064D510 | 00649BA0, 0064B6E0 | `GM1706_00649BA0_MU.cpp`, `SUB11301925_0064B6E0_MU.cpp` |

It was not built on 30 December 2026: nothing here can compile, and every step below ends in the integrator.
Each of the six second sources holds exactly one function (one `text` row in `reconstruction/decompiled.txt`),
so each case empties a source, which no tool does today.

## What happens now

- `tools/sc4.py` `submit_merge`: grades the file, collects the integrated sources of its TAKEN functions and
  refuses unless there is exactly one. It runs no pre-check; it appends `// merge-into:` and `// merge-vas:`.
- `tools/sc4.py` `cmd_integrate` (the loop over `submissions/merge/`): runs `tools/tumerge.py <into> <file>@<merge-vas>`,
  needs `READY`, and queues `dec/mg<stamp>_<VA>_m.cpp:!<Into>.cpp` for `tools/intq2.py`.
- `tools/tumerge.py` `combine`: with `@VAs` it keeps the blocks `only | vas_of(base)`. The body of a function from
  a second source is cut out, and with it the match. `verify` calls `intq2.precheck`, that is
  `dec.sh --src <the one source>`: a function another source places is TAKEN, and `intq2.judge` refuses TAKEN.
- `tools/intq2.py` `plan_moves` (28 December, `INTQ_MODE=serial` only) moves functions between sources: a `!`
  replacement that no longer supplies a function and another file of the same run that does form a group, judged
  with `check.py --free <VAs>` and `judge`, registered, built and restored as one (`release`, `moves_error`).
  The source that gives up must still be a queue item that compiles and has a summary line.

## What has to change

1. **`submit_merge`** (only the branch `len(owners) > 1`; the one-source branch stays byte for byte):
   pick the target as the owner with the most TAKEN functions (ties: lowest VA), write `// merge-into: <target>`,
   `// merge-also: <other sources>` and `// merge-moves: <their VAs in the file>`. Judge before filing, as
   `plan_moves` does: `check.py work/<stem>.obj --hints <file> --src <target> --free <moved VAs>`, then
   `intq2.judge(item, out)`; file only when it returns nothing and every listed VA and every moved VA is MATCH.
   Off unless `SC4_MERGE_MULTI=1`.
2. **`tumerge.py`**: a new `--moves VA,VA`. `combine` adds them to `keep` and to `vas`; `verify` uses
   `check.py --free` plus `intq2.judge` in place of `intq2.precheck` when moves are given. Without the option
   nothing changes.
3. **The source that gives up.** When it keeps other functions: write it without the moved blocks (the cut
   `tumerge.combine` already makes for unlisted blocks) as `dec/mg<stamp>_<stem>_rest_m.cpp` and queue it as
   `:!<Source>.cpp`; `plan_moves` then needs nothing new. When it is emptied (all six cases): `intq2` needs a
   removal item, for example `-:!<Source>.cpp`: `Item` without a file, `precheck` passes, `plan_moves` counts all
   its text rows as lost, `process` calls `release`, deletes `src/<full>` and `place/src/<map>` and registers
   nothing, `moves_error` checks that every function is placed once by the group, and `restore` puts the file back
   when the build is not IDENTICAL. About 40 lines in `Item.__init__`, `precheck`, `process` and `fprocess`.
4. **`cmd_integrate`**: for a merge file with `// merge-also:`, pass `--moves`, queue the merged file and one line per
   giving source, and run that group in its own `INTQ_MODE=serial` call before the fast run (`plan_moves` is not in
   fast mode). A group that is refused stays in `submissions/merge/` as "needs a manual merge", as today.

## How to prove it before use

In the container: build one of the cases by hand (00503030: target `GM96_004FD750_M.cpp`, giver
`SUB12270125_00500680_M.cpp`), run the group through `INTQ_MODE=serial`, and require IDENTICAL, the full-placement
check, and `decompiled.txt` rows that place 004FD750, 00500680 and 00503030 once each from the merged source.
Then a refused group (one moved function made DIFF) must leave the tree as it was.
