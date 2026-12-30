# Tool latency: where the time of a command goes

What a worker's commands cost before and around the compiler, what was changed about it, and what still has to
be measured on a machine that has the build container. Nothing here changes what a compile produces: the
compiler, its flags and its inputs are the same in every mode.

**Measured** below means: timed on a Linux machine without Docker, without the game binary and without
`capstone` (Python 3.13, 4 cores, warm file cache, best of 5 runs). **Inferred** means: read from the code, or
taken from figures the project recorded earlier. No compile was run for this document.

## Switches

| Variable | Default | What it does |
|---|---|---|
| `SC4_CACHE=0` | on | turns off the parsed-table caches and the submodule stamp (`.local/cache/`): every call parses `work/fndb.tsv` and `reconstruction/decompiled.txt` and asks git, as before |
| `SC4_FASTDEC=1` | off | `tools/dec.sh` hands over to `tools/decfast.py`, the same steps in one Python process; `tools/var.py` calls it without starting a shell |
| `SC4_OBJCACHE=1` | off | the object cache (`tools/objcache.py`) for `check`/`dec.sh` and for `./sc4 struct` compiles; implies the `decfast.py` path. `strict`: hash every file and ask docker for the image at every compile |
| `SC4_OBJCACHE_DIR`, `SC4_OBJCACHE_MAX_MB` | `.local/cache/obj`, 2000 | where the objects are kept, and the size at which the least recently used go |
| `SC4_VAR_BATCH=1` | off | `tools/var.py run` compiles all variants in one cl call per flag set (`tools/scanb.py`) |
| `SC4_TIMING=1` | off | every tool appends its phases to `.local/timing.log`; `python tools/timing.py` prints them with durations |

The first row is on by default because it could be run and tested here end to end. The others touch the compile
path, which could not be run here; they are off until the measurements at the end of this page have been made.

## 1. Start-up (measured)

The 6.6 s of one `status-of` in a fresh clone was the first-run step of `tools/submodules.py`: `prereq` was not
checked out, and the first command clones it (3.7 s here on a second try, with the rest of the 6.6 s a cold file
cache). Every later call took 0.32 s. Of that:

| Part of `./sc4 status-of <VA>` | Before | After |
|---|---|---|
| Python start and imports (`sc4.py`, `pkt.py`; standard library only) | 0.03 s | 0.03 s |
| `git config` + `git submodule status` (`tools/submodules.py`, at every start) | 0.04 s | 0 (stamp) |
| parse all of `work/fndb.tsv` (15 MB, 35,648 rows, `csv.DictReader`) | 0.17 to 0.23 s | 0.01 s (one row read) |
| parse all of `reconstruction/decompiled.txt` (4.7 MB, two regular expressions per line) | 0.05 to 0.16 s | 0.007 s |

Per command, wall time of `python3 tools/sc4.py ...`, `SC4_CACHE=0` against the default:

| Command | Before | After | What is left |
|---|---|---|---|
| `status-of <VA>` | 0.336 s | 0.076 s | Python start, imports, two small pickles |
| `packet <VA> --notes` | 0.329 s | 0.072 s | the same |
| `note <VA> "..."` (claims off) | 0.333 s | 0.062 s | the same |
| `packet <VA>` | 0.950 s | 0.445 s | `tools/pkt.py` runs as a second process; `work/gx/ctnames.py` parses three TSVs (0.13 s), vtable context (0.10 s), three git calls (0.08 s) |
| `queues` | 0.413 s | 0.219 s | the whole table is needed (0.06 s from the cache); `lane_info` parses `work/burn/lane_*.tsv` nine times (0.14 s) |
| `next --json --no-claims` | 0.987 s | 0.537 s | the `pkt.py` process as in `packet` |
| `check <file>`, up to the compile | 0.36 s | 0.14 s | `sc4.py` start (0.04 s), a second Python for `var.py status` (0.06 s), see section 2 |
| `bytes`, `asm` | 0.09 s, 0.29 s | 0.05 s, 0.14 s | could not run to the end here (no `work/reference.exe`, no `capstone`) |
| `release <VA>` (claims on) | 0.83 s | 0.77 s | two `gh` calls of the claims thread; not touched |

On Windows every part is slower (process start, file opens, git), so the absolute gain there should be larger;
that is inferred, not measured. Module imports were not worth changing: all of `sc4.py`'s top-level imports are
from the standard library and cost 15 to 20 ms together; the heavy ones (`capstone`, `intq2`, `claims`) were
already imported inside the functions that use them.

### What was changed

- `tools/fastdb.py`: the parsed form of a table is kept under `.local/cache/<name>.cache`. `sc4.fndb()` returns
  the same dict as before (0.06 s from the cache instead of 0.17 to 0.23 s). `sc4.fndb_rows(vas)` returns only
  the rows of the VAs asked for and reads just those from the cache file; `status-of`, `note`, `packet` and
  `check` use it, since they look up a handful of rows. `integrated_map()` and three loaders in `tools/pkt.py`
  are cached the same way.
- `tools/submodules.py`: when git said that every submodule is in place, that is remembered together with the
  size and time of `.gitmodules` and of the git index (which records each submodule's commit) and the commit
  each submodule is at. While these are the same, git is not asked again. Any `git add`, commit or pull changes
  the index and costs one more check.

### Why a cache here cannot be stale

- A cache is used only if the source file has exactly the size and modification time (in ns) it had when it was
  parsed. Both are taken before and after the read that was parsed; if they differ, nothing is cached.
- A source modified less than two seconds before it was parsed is not cached: a second write within the same
  clock tick and with the same size could not be told apart. (git treats its index the same way.) `tools/fndb.py`
  rewrites `fndb.tsv` in place; the parse still goes through `fndb_text`, under its lock.
- A cache file that is cut off, damaged, from another version of `fastdb.py` or of Python, or made for another
  path is ignored and written again. It is replaced atomically.
- `tests/test_latency.py` covers each of these, and compares the cached tables with a fresh parse of the real
  `work/fndb.tsv` and `decompiled.txt`.

## 2. The compile path of `./sc4 check file.cpp` (read, not run)

| # | Step | Where | Processes |
|---|---|---|---|
| 1 | `sc4` (sh) starts the project Python with `tools/sc4.py` | `sc4:6` | sh, python |
| 2 | scratch folders, submodule check | `tools/sc4.py:2398` | 2 git (now 0) |
| 3 | `grade`: imports `fndb`, `var`, `flagcheck`, `layout`; checks the flags line | `tools/sc4.py:1088` | |
| 4 | `var.py status <file>` as a new process | `tools/sc4.py:1103` | python |
| 5 | `dec_run` starts `sh tools/dec.sh <file>` | `tools/var.py:66` | sh, dirname, basename |
| 6 | `flagcheck.py` on the file | `tools/dec.sh:27` | python |
| 7 | the flags line is read seven times with `head -1 | grep` (o1, od, eh, icl, vc6, vc6pp, vc70) | `tools/dec.sh:28-72` | 14 |
| 8 | all project headers are concatenated and hashed; copied to `buildroot/try/include` when the hash changed | `tools/dec.sh:36-42` | cat, md5sum, cut, cat (and 2 cp) |
| 9 | the source is copied to `buildroot/try/`, the batch file is made from `tools/dec_template*.bat` | `tools/dec.sh:43,84` | cp, sed |
| 10 | `cbox.sh run cmd /c <job>`: computes the container's name, checks the job server's heartbeat | `tools/cbox.sh:15,72,91` | sh, dirname, cygpath, tr, sha1sum, cut, find |
| 11 | `cjob.py` writes `<name>.job` into `buildroot/try/q` and polls for `<name>.done` (20 to 100 ms steps) | `tools/cbox.sh:96`, `tools/cjob.py:39-75` | python, cygpath |
| 12 | in the container, `cserve.ps1` sees the job within 40 ms and starts `cmd /v:on /c call <job>` | `tools/cserve.ps1:16-25` | cmd |
| 13 | the job: `call vsvars32.bat`, `cd`, `del`, `cl ... | findstr` | `tools/dec_template.bat` | vsvars32.bat and what it starts, cl (c1xx, c2), findstr |
| 14 | the job file is removed, the object copied to `work/<stem>.obj` | `tools/dec.sh:89,93` | rm, cp |
| 15 | `check.py <obj> --hints <file>`: loads capstone, `work/reference.exe`, `functions_all.tsv`, symbol and map tables | `tools/dec.sh:94` | python, grep |
| 16 | back in `sc4.py`: `var.measures` for every DIFF; on UNPLACED a second `check.py`; on MATCH `keep.py`, which runs `dec.sh` again on the match-only copy (a second compile), then `intq2.precheck` | `tools/sc4.py:1115,1169,1180` | python (+ all of 5 to 15 again) |

That is about 35 processes on the host for one compile, most of them started by a shell under Git for Windows,
where starting a process is slow.

**The container is already warm.** `tools/cbox.sh` keeps one container per checkout running, and
`tools/cserve.ps1` is a job server inside it, started once (`cbox.sh:71-86`). No container is created per call, and
since 13 Nov no `docker exec` either: `cbox.sh` only looks at the heartbeat file, and `ensure` (four
`docker inspect` calls, about 4 s by the note in `cbox.sh:98`) runs only when the heartbeat is stale.

**What remains per call**, in the order I expect them to matter (inferred):

1. The host side of `dec.sh`: about 25 helper processes and three Python starts (`flagcheck.py`, `cjob.py`,
   `check.py`). `SC4_FASTDEC=1` removes all but `check.py`: `tools/decfast.py` does steps 5 to 14 inside the
   `var.py` process (it reads the first line once, compares the headers byte for byte instead of hashing them
   with a pipeline, writes the same batch file, queues the same job). `tests/test_latency.py` runs the real
   `dec.sh` and `decfast.py` against the same stand-in container for 25 kinds of flags line and checks that the
   batch file is byte-identical and the output and exit code are the same.
2. `vsvars32.bat` at the start of every job (`dec_template.bat:2`, `dec_template_icl.bat:2`,
   `trees.py:298`). The Visual Studio environment is not kept: each job is a new `cmd.exe`. `tools/scanb.py` and
   `work/prm/pat_prm.py` already compile without it ("the container's environment already has the compiler",
   `pat_prm.py:85`), and `scanb.py` states the same output. Not changed here, because it cannot be shown without
   the container that the environment is identical. Recommendation: on the real machine, run
   `set` before and after `vsvars32.bat` inside the container and compare `PATH`, `INCLUDE`, `LIB`; if only
   order-irrelevant entries differ, compile the same 200 files with and without the line and compare the objects;
   then drop the line from `dec_template.bat`. A server that keeps one `cmd.exe` with the environment loaded is
   the alternative if they do differ.
3. Queue polling: up to 40 ms until the server sees the job, then 20 to 100 ms steps on the client. Small.
4. `check.py` starts from nothing for every file: it loads capstone, the reference image and the
   reconstruction tables. `tools/scanb.py` keeps check processes alive for a whole scan (`scanb.py:101-143`); a
   single `check` cannot share one without a persistent host-side server. Not done; see section 5.
5. A MATCH runs `keep.py`, which calls `dec.sh` a second time for the match-only copy (`sc4.py:1180`). Its file
   name carries the process id; with `SC4_OBJCACHE` set it carries a hash of the text instead, so that the cache
   can serve it (section 3).

## 3. The object cache (`SC4_OBJCACHE`, default off)

`tools/objcache.py` stores an object and the compiler's output under the sha256 of everything the compile read,
in `.local/cache/obj/<2 hex>/<key>.{obj,log,ok}`. The parts follow `fingerprint` in
`tools/structwork/trees.py`, narrowed from "everything an object check depends on" to one compile.

### The key of a `check` compile (`decfast.cache_key`)

| Part | Why |
|---|---|
| the batch file's bytes, after the template is filled in | the template, the compiler chosen, every option, the response file's name, the paths |
| every response file the batch file names (`buildroot/SC4000Projects/Ep1/flags*.rsp`), followed recursively | the flags the build tree really has |
| every `C:\SimCity4\...` path and every `/I` folder named in the batch file or a response file, hashed as a whole tree: `try/include`, `SC4000Projects/Ep1/include`, `ThirdParty/STLport-4.6.0/stlport`, and for the other compilers `ThirdParty/VC6`, `VC6PP/BIN/C2.DLL`, `ThirdParty/VC70` | every header an `#include` can find through an include folder, and the mounted compilers themselves |
| for every name in an `#include` of the source (and of any file found for such a name): the file of that name beside the source in `buildroot/try/`, or the fact that there is none | a quoted include is looked up beside the including file first; a file appearing there later must miss |
| the source's file name and bytes | `__FILE__`, the messages, the object's name |
| the image the build container runs (`docker container inspect`) | the compilers and headers that are not on the mount (VS .NET 2003, Intel C++) |
| the scripts between the tool and the compiler: `objcache.py`, `decfast.py`, `dec.sh`, `cbox.sh`, `cjob.py`, `cserve.ps1`, `flagcheck.py`, `structwork/trees.py` | a change in how a compile is run empties the cache |

Not cached at all: a source in which an `#include` takes its name from a macro (in the source or a file beside
it); a compile for which docker does not name the image; a compile that left no object (errors are compiled again
every time); a compile during which any part of the key changed (the key is computed again afterwards and must
be the same, as `trees.check` does with its fingerprint).

Whole folders are hashed instead of the exact preprocessed closure. That is deliberate: finding the closure
would need the compiler's own preprocessor in the container, and a hash that is too wide only costs hits, never
correctness. The price: any edit of a header in `reconstruction/include` misses every cached `check` object.

Two things are remembered rather than recomputed, unless `SC4_OBJCACHE=strict`:

- a file's hash, by its size and modification time, and only when the file was written more than two seconds
  before it was hashed (`.local/cache/obj/filehash.memo`);
- the container's image, for ten minutes and only while the job server's process id is the same. `cbox.sh`
  trusts a running container for the same ten minutes without looking (`cbox.sh:98`). After rebuilding the
  image, run `python tools/objcache.py clear` or use `strict`.

### The key of a `struct` compile (`trees.side_keys`)

Per source of the sets compiled with a response file (`game`, `o1`, `eh`, `o1eh`, `od`): the command and its
response file as laid out in that side's folder, the whole `include/` tree of that side, the STLport tree, the
image, the scripts, the path the source is compiled under and its bytes, and files beside the source that an
include could find. Sources of `icl`, `vc6`, `vc6pp`, `vc70` go through `build.bat /sub` and are always compiled.
`compile_side` takes the hits from the cache, compiles only the rest in its usual batches, and stores the new
objects when the keys are still the same after the compile. The folder of a side carries the process id; the key
does not (sources are compiled by relative path).

### Where hits come from

- `./sc4 struct check`, `verify`, `adopt`: every run compiles a "before" side from the base commit. While the
  base commit is the same, that side is identical from run to run, so after the first run it is not compiled
  again: about half of the compile work of every later run. `struct adopt` over several headers, and its retries
  of sources "alone if need be", compile the same before-side sources many times. The "after" side hits for every
  source whose text is unchanged as long as no header changed (retries, a sample followed by the full check).
- `check` on a file that was compiled before with the same headers: checking a saved variant after
  `var.py run --save`, `var.py ours`/`diff` after a `check`, `submit` after `check`, a sweep or regrade of
  `dec/` files through `dec.sh` (`pkt.py:119`, `equiv.py:1923`, `intq2`'s pre-checks) when headers did not move.
- The second compile of every `check` that has a MATCH: the match-only copy `tools/keep.py` writes. Without the
  cache it is `.local/precheck_<pid>.cpp`, a name that could never hit. With `SC4_OBJCACHE` set it is
  `.local/precheck_<hash of its text>.cpp` (`sc4.precheck_file`). The name is also the name of the files in
  `buildroot/try/` and of `work/<stem>.obj`, which every check on the checkout shares, so the name is taken by
  creating the file exclusively: a second check of the same text that runs at the same moment gets the
  per-process name (a miss, as before), and checks of different texts never share a name.
- Not from the permuter (`work/prm/pat_prm.py` has its own compile loop and new text in every variant) and not
  from `var.py run` (its scratch files are named after the process id, and the name is part of the key).

A hit returns the stored bytes. They are byte-identical to what the compile wrote then; whether a second real
compile of the same inputs is byte-identical to the first (it should be: no `/Zi`, no timestamps in the key) is
one of the things to confirm below.

## 4. Batching

| Tool | One cl call for many sources? | Where |
|---|---|---|
| `trees.compile_side` (struct work) | yes, 40 per call per flag set | `trees.py:25,294` |
| `fndb.py scan` | yes (`scanb.py`, "~80x faster, same output", `fndb.py:409`) | `scanb.py:38` |
| the permuter | yes, 32 variants per call | `pat_prm.py:71-96` |
| `./sc4 check` | one file, nothing to batch | |
| `tools/var.py run` (variants) | **no**: one `dec.sh` per variant, `--jobs` at a time | `var.py:560-583` |

cl stops at the first fatal error (C1xxx) and compiles nothing after it. `scanb.run` is safe against that: a
file without an object *and without a message of its own* is sent through the one-file path
(`scanb.py:197-201`); `struct_adopt.py` compiles such sources again, alone if need be (`struct_adopt.py:302,426`).
`compile_side` reports them as `no object` and leaves the retry to its caller.

- `var.py run`: with `SC4_VAR_BATCH=1`, all variants go through `scanb.run` (one cl call per flag set, check
  processes shared), and anything `scanb` did not answer falls back to `dec_run`. Default off: it could not be
  run here. By the project's own figures (2.7 s per `dec.sh`, 0.03 to 0.15 s per variant in a batch,
  `pat_prm.py:8`) ten variants should take about 3 s instead of 27 s of compile time.
- The permuter calls `docker exec` directly (`pat_prm.py:96`), not the job server, although `cserve.ps1` was
  written because each `docker exec` leaks a host process. `work/` was out of scope here. Recommendation: use
  `cjob.run(W(wd + 'job.bat'), timeout=...)` as `scanb.py:63` does, and keep `docker exec` for the kill.

## 5. Shares of a typical `check`, and why not another language

By the project's own figure a `dec.sh` run takes 2.7 s, and a variant compiled in a batch 0.03 to 0.15 s
(`pat_prm.py:8`). With what was measured here:

| Share | Time | Basis |
|---|---|---|
| Python that is ours to speed up (`sc4.py` and `var.py` start, table parsing) | 0.36 s before, 0.14 s now | measured here; more on Windows |
| cl itself for one file (start, headers, code generation) | roughly 0.1 to 0.4 s | inferred from the batch figure; a single file also pays cl's start |
| process and environment set-up: about 25 shell helpers, `flagcheck.py`, `cjob.py`, `vsvars32.bat`, queue polling, `check.py` loading capstone and the reference image | the remaining 2 s or so of the 2.7 s | inferred |

So Python computation is about a tenth of a `check`, the compiler another tenth, and the rest is starting
processes and loading the same things again. Rewriting the tools in a faster language would speed up the
smallest of these parts. What pays is starting fewer processes (`SC4_FASTDEC`), not compiling what was compiled
before (`SC4_OBJCACHE`), compiling variants together (`SC4_VAR_BATCH`), and dropping `vsvars32.bat` once it is
shown to be redundant. The next step after that would be a host-side check server that keeps `check.py`'s tables
loaded, as `scanb.py` does within one scan.

## 6. To measure on the real machine

Run from the repository root, in Git Bash, with the container up. `F` is any draft that compiles, for example
the start file of a `./sc4 packet <VA>`.

    F=.local/work/<VA>/<VA>.cpp
    # two objects are the same when they agree from byte 9 on: bytes 5 to 8 of the header are the time of the
    # compile (TimeDateStamp), so a plain cmp fails unless both compiles fell into the same second
    objsame() { cmp <(tail -c +9 "$1") <(tail -c +9 "$2") && cmp -n 4 "$1" "$2"; }

    # 1. start-up, before and after
    time (SC4_CACHE=0 ./sc4 status-of <VA>)
    ./sc4 status-of <VA>; time ./sc4 status-of <VA>

    # 2. where one check spends its time, as it is today
    python tools/timing.py --clear
    SC4_TIMING=1 ./sc4 check $F; python tools/timing.py
    #    "dec.sh start" -> "dec.sh prepared": the shell helpers; "prepared" -> "compiled": queue, vsvars32.bat, cl;
    #    "compiled" -> "checked": check.py

    # 3. the same in one process; the output must be the same
    ./sc4 check $F --json > a.json; cp work/<VA>.obj a.obj
    SC4_FASTDEC=1 SC4_TIMING=1 ./sc4 check $F --json > b.json; python tools/timing.py
    cmp a.json b.json && objsame a.obj work/<VA>.obj

    # 4. the object cache: a miss, then a hit, same bytes and same output
    python tools/objcache.py clear
    SC4_OBJCACHE=1 SC4_TIMING=1 ./sc4 check $F --json > c.json; python tools/timing.py     # "dec cache miss"
    SC4_OBJCACHE=1 SC4_TIMING=1 ./sc4 check $F --json > d.json; python tools/timing.py     # "dec cache hit"
    cmp a.json c.json && cmp a.json d.json && objsame a.obj work/<VA>.obj
    #    with a MATCH in $F the second line must show "dec cache hit" twice (the file and its match-only copy)
    python tools/objcache.py stats

    # 5. is cl deterministic? (the cache assumes it) two real compiles of the same file, compared
    sh tools/dec.sh $F > /dev/null; cp work/<VA>.obj 1.obj; sh tools/dec.sh $F > /dev/null; objsame 1.obj work/<VA>.obj

    # 6. struct work: the second run must not compile the "before" side, and must say the same
    time ./sc4 struct check > s1.txt
    time (SC4_OBJCACHE=1 ./sc4 struct check > s2.txt); time (SC4_OBJCACHE=1 ./sc4 struct check > s3.txt)
    diff s1.txt s2.txt && diff s1.txt s3.txt; python tools/objcache.py stats
    python tests/struct_objects.py; SC4_OBJCACHE=1 python tests/struct_objects.py

    # 7. variants in one cl call: same table, less time
    time python tools/var.py run <variants.cpp> --va <VA> --jobs 4 > v1.txt
    time (SC4_VAR_BATCH=1 python tools/var.py run <variants.cpp> --va <VA> --jobs 4 > v2.txt); diff v1.txt v2.txt

    # 8. is vsvars32.bat needed? inside the container:
    #    set > before.txt & call "C:\Program Files\Microsoft Visual Studio .NET 2003\Common7\Tools\vsvars32.bat" & set > after.txt
    #    fc before.txt after.txt

If 3 to 7 hold, set `SC4_FASTDEC=1` and `SC4_OBJCACHE=1` in the workers' environment, and `SC4_VAR_BATCH=1` only
if step 7 also shows less time (see the measurements below). A difference in any `objsame`, `cmp` or `diff` is a
bug in the new path: unset the variable and nothing of it runs.

### Measured by a tester on 30 December (Wine in a Linux VM, not the Windows container)

The set-up was a stand-in: Wine in a Linux VM with a compile process that stays up. These figures do not answer
the questions for the Windows container, where start-up costs more and the savings can be larger.

| What | Result |
|---|---|
| `./sc4 check F --json`, no switch | 2.48 s (three runs: 2.48, 2.48, 2.49) |
| the same with `SC4_FASTDEC=1` | 2.38 s; same JSON, same object except the time stamp |
| the same with `SC4_OBJCACHE=1`, miss | 2.48 s; same JSON, same object except the time stamp |
| the same with `SC4_OBJCACHE=1`, hit | 2.08 s (2.08, 2.10); only the first of the two compiles hit, the second was `precheck_<pid>.cpp` (since fixed, not measured again) |
| where a check spends its time | 0.69 s compile and 0.41 s `check.py`, twice; the rest is start-up |
| two plain compiles of one file | differ in the time stamp only (step 5) |
| `./sc4 struct check`, 2 changed sources | 3.40 s without the cache, 3.55 s on a miss, 0.71 s on a hit; the same report |
| `tests/struct_objects.py` | the same table with the cache off (63 s) and on (67 s) |
| `SC4_VAR_BATCH=1`, 16 variants, `--jobs 4` | no gain: 4.51 s and 4.52 s against 4.15 s and 4.40 s; same table |
| the same with one variant that does not compile | 2 s slower: 6.69 s against 4.70 s |
| `vsvars32.bat` (step 8) | it changed the environment: 69 variables before, 74 after. Added: `DevEnvDir`, `FrameworkDir`, `FrameworkSDKDir`, `FrameworkVersion`, `MSVCDir`. Changed: `INCLUDE`, `LIB`, `PATH` (`atlmfc` and `include` in another order, the `prerelease` folders added) |

What follows from it: `SC4_VAR_BATCH` showed no gain in this set-up and costs time when a variant fails, so it
stays off until step 7 shows a gain on the real container. The `vsvars32.bat` call must not be dropped from the
templates on this evidence: here the environment came from the stand-in, and it did change; only step 8 inside
the real container can show that the call is not needed.

Tests: `python tests/test_latency.py` (72 tests, no container needed).
