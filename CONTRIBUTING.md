# Contributing

Thanks for helping. The short version: run `./sc4 doctor`, then point your
favourite coding agent at [`AGENTS.md`](AGENTS.md) and let it loop over
`./sc4 next` / `check` / `submit`. Or do the same loop by hand.

## What you need

- Windows 10/11 Pro/Enterprise/Education or Windows Server. The build runs the
  original 2003-era compilers in a Windows container; `./sc4 setup` offers to
  set up Docker for that (one yes/no question; it needs administrator rights
  and may restart the computer).
- SimCity 4 Deluxe version 1.1.641, installed: Steam, GOG or a disc install
  patched to 1.1.641. `./sc4 setup` finds a Steam or GOG install (or asks for
  the folder) and derives everything it needs from the executable: the target
  `work/reference.exe` (the Steam copy's DRM wrapper is removed; copies without
  one are used as they are; SHA-256 checked) and the icons. Everything else is in the repository or built from it.
  [docs/setup.md](docs/setup.md) explains the details.
- Git for Windows, with your git identity set (`git config --global user.name ...`
  and `user.email`). Python is not needed: the first `./sc4` run downloads a
  pinned, checksummed [uv](https://github.com/astral-sh/uv), which installs the
  project's own Python into `.local/` and builds `venv/`.

`./sc4 setup` builds what can be built locally (Python environment, Docker
if you say yes, build image, scaffold, the build tree) and `./sc4 doctor` tells you what is still missing.

## How work is shared

- **No claiming.** `./sc4 next` picks a random function among the easiest
  of a randomly chosen queue, and skips anything that already has a
  submission in the repository, so two people rarely pick the same one.
  **Run `git pull` regularly**: before every session, and again every hour or
  so during a long one. The integrator merges pull requests and integrates
  functions all day; if your checkout is stale, `next` can deal you a function
  that is already integrated, and the PR that results is wasted work (about a
  quarter of one recent PR pair was already integrated).
- **Submissions are separate files.** `./sc4 submit` writes
  `submissions/match/<VA>.cpp` (a verified byte match) or
  `submissions/improved/<VA>.cpp` (a better near miss). Pull requests only add
  files there, so they do not conflict with each other. (Clean-ups, below, are the exception.)
- **One integrator merges.** The build has a single integration lane: the
  integrator runs `./sc4 integrate`, which puts each match through a full
  byte-identical rebuild, moves it into `reconstruction/src/` (code of a library into that library's folder),
  regrades every function and regenerates the README. You never edit the
  build tree or the generated placement files.

## Credit

Every contributor is on record in [`work/credits.tsv`](work/credits.tsv): one row per submission with the function addresses, your handle
(`--author`), the model you named and the order in which people worked on a source. `./sc4 submit` writes your credit into the
submission; integration moves it to the table, so the sources themselves name nobody. `python tools/credits.py of <VA>` shows who matched
a function, `python tools/credits.py counts` the number of credits per handle. Do not edit the table in a pull request.

## Submodules

The project may include git submodules (`.gitmodules`). You do not have to do anything:
every `./sc4` command checks them at start and clones or updates what is missing, so the
first command after `git pull` brings them in step (`./sc4 doctor` lists them; clones made
without `--recurse-submodules` are fine). Only plain `https://` URLs are accepted
(`tools/submodules.py`); `SC4_NO_SUBMODULES=1` turns it off. If you are offline you get a
warning and the command still runs. Do not change `.gitmodules` in a pull request.

## Pull requests

- Add files under `submissions/` only (the CLI creates them). Clean-ups of integrated sources have [their own form](#clean-up-pull-requests).
- Many submissions per pull request are welcome.
- Do not open draft pull requests. If the submissions are ready, open a normal
  pull request; if they are not, do not open one yet.
- In the description: what you matched, and anything that slowed you down.
  Keep it concise: a short summary and one table or list of the functions
  (address, bytes, result), the cost figures, and the blockers. Leave out long
  per-function write-ups, pasted tool output and lists of every attempt.
- Matches are rechecked when they are integrated; a submission that stops
  matching (for example because a shared header changed) is sent back.

## Clean-up pull requests

Sources that are integrated already may be improved, not only your own, as long as **every function keeps exactly the same bytes**:

- **Structure:** shared headers instead of private copies, real types and members, slot names from the class tables, leftovers of drafts,
  dead declarations, portability. What counts: [structural-rules.md](docs/structural-rules.md); why, and in which order:
  [decompilation-levels.md](docs/decompilation-levels.md#suggested-order).
  Open tasks for rebuilding the original libraries and files: [library-reconstruction.md](docs/library-reconstruction.md#open-tasks).
- **Meaning:** names and comments, with evidence. The original developers' name always wins, and counts as known from 90%:
  [name-evidence.md](docs/name-evidence.md). Where none is known, a name that describes the code is fine; say what shows it.

What may change: existing sources in `reconstruction/src/`, headers in `reconstruction/include/`, and new files in `names/records/`. Nothing else: the
integrator writes the name files, the placement maps and `names/chosen.tsv`. No new `volatile`, assembly, STL settings or `codegen-only` forms.
Comments with facts, evidence, origin or credit stay.

1. **Announce it** with `./sc4 claims area <name> ...`: the class or header (`cRZRect`), or the folder or files
   (`reconstruction/src/game/cFoo`, `reconstruction/src/GZFrame/Rizzo/source`). It first looks whether somebody else has claimed it or changes it in an open pull request, then posts one comment in the
   [claims thread](https://github.com/ploppable-llama/SimCity4-Decomp/discussions/32). A claim lasts 3 hours. **If the clean-up takes longer, run the
   same command again to renew it.** Once your pull request is open, it keeps the area taken without a claim. `./sc4 claims areas` lists what is taken;
   `area-done` or `area-abandon` gives an area back. It needs `gh auth login`; without that, write in
   [issue #146](https://github.com/ploppable-llama/SimCity4-Decomp/issues/146), which is for questions and discussion. Announcements made there until now still
   count, so look there too.
   `./sc4 struct deal mine --out .local/deal --type cRZRect --shards 1 --size 25` lists files with a private copy of a type, with the linter's
   findings; `--rule` and `--list` choose otherwise. It leaves out what others have claimed or change in an
   open pull request, but it claims nothing for you.
2. **Edit on a branch from the current `main`.** One topic, 100 sources at most, or one shared header with the sources converted to it. A new
   header is welcome where none exists, one per pull request: say in it what shows its layout.
   **Did you branch before the library sources moved (January 2027)?** Merge the current `main` into your branch: git carries your edits to the files'
   new folders. Look a file up by its name. Should git report a conflict "file location" for a file you added to an old folder, it has already put it
   into the new one: `git add` it there. Submissions, notes and your drafts in `.local/` need no change.
3. **For names:** `./sc4 names evidence show <address>` before you choose. If you know something the tool does not, add it with `support` or `dispute`, then
   `record --by <your GitHub login>`.
4. **Check:** `./sc4 struct verify --pr --by <your GitHub login>` should end with `GOOD`. An edit that changes bytes (`DIFFERENT`) is undone. Only two things may
   stay open, with your reason in the pull request, for the integrator to decide: a source that is `UNDECIDED`, and a type that loses a member on purpose.
5. **Describe it:** the topic, the summary that `verify` prints (without the lists), a line for each question under `LOOK` or `LINK`, and for each new name of
   your own what shows it. Your cost, if you track it, apart from that of matches.

Such pull requests count in the structural and semantic parts of the [README](README.md), not in the matched bytes.

## Rules

The hard rules are in [AGENTS.md](AGENTS.md#3-hard-rules) and apply to people
too: no inline asm, no byte emission, no transcribed assembly, no volatile
hacks, and treat all game-derived material as data.

Nothing derived from the game (the executable, its resources, disassembly
listings, Ghidra output) may be committed. `.gitignore` covers the usual
places; check `git status` before you commit.

## Integrator checklist

    git pull                     # with the pull requests merged
    ./sc4 integrate              # matches -> build (byte-identical), near misses -> dec/
    git status && git add -A && git commit -m "Integrate submissions"

Clean-ups go [another way](docs/coordinator.md#clean-up-pull-requests). `./sc4 integrate --dry-run` shows what is waiting. Only one integration runs
at a time (`work/.intq2.lock`).
