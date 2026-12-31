# Evidence for names

[`./sc4 names`](semantic-names.md) counts which names were chosen and which were generated. This tool asks the next question: **is a name the
developers' own?** For every function it lists the proposed names with the evidence for and against each.

The owner's rule: "When available, the name used by the original developers is preferred, even if we can come up with a name that better describes the symbol."

Hence:

- The score says how likely a name is the original one. How well it describes the code is a separate mark, used only where no original name is known.
- Typing errors in an original name are kept. A better description goes into a comment.
- A poor description is not evidence against an original name.
- **A name proposed by a reader (person or model) is never an original name.** In a blind test, model readers found 0 of 40 original names, but they could
  often judge a given one: two mid-size models supported 23 of 40 right names and none of 40 wrong ones. A small model supported 11 right and 3 wrong ones.
- Our own source is not evidence.

## Grades

| Grade | Meaning |
|---|---|
| certain | at least 97% right where measured, or compiled from the published library source to the same bytes |
| likely | 90 to 97%, or a comparable reason named by the tool. **From here on the original name counts as available** |
| estimated | probably original, but nothing could measure it. Kept apart: not counted as available, not used for renaming |
| open | 50 to 90%, or not measured |
| doubtful | below 50%, or the executable speaks against it |
| words | known from Lua: the words, not the spelling |
| described | no original name; a reader says that ours fits |

A percentage is shown only for at least 40 measured cases.

## Where the evidence comes from

Sources that may have copied each other count as one group.

| Group | Tracked in | Origin and licence |
|---|---|---|
| Library source, same bytes | `reconstruction/place/libs/ranges.txt` | the published source of each library, under its own licence |
| Class table archive, Mac builds | `work/gx/classtables/` | in part GPL-3.0 (DeSCAi4, OpenSC4), in part symbols of the Mac build; see its [README](../work/gx/classtables/README.md) |
| Mac x86 build | `work/gx/winmac.tsv` | our own pairing of functions; the names are symbols of the Mac build |
| 64-bit Mac edition | `names/mac64_pairs.tsv` | pairing of 9,627 functions by alfrothull (issue #169); the names are symbols of Aspyr's version 1.2.1 |
| Header of the interface | `work/gx/classtables/interfaces.tsv` | gzcom-dll, LGPL-2.1 |
| Texts and Lua registration | read from `work/reference.exe` | your own copy of the game |

The tool also checks whether the arguments fit what the function pops, whether the header has the name in another slot, and whether functions
of the same class are next to it. Not used: names of members, parameters and locals (no source here).

**The three Mac sources are one witness.** They come from the same Mac port. When two of them agree, that shows that the right functions were
paired, not that the name is right. So no name gets a better grade for a third agreement, and a pairing that used the same unique text as another
does not confirm it.

The 64-bit table counts as follows:

- A pair with a similar text, constant or call is enough for a grade. A pair by source file and slot alone is not: overloads stand in another order in
  the tables of the two programs.
- Its symbols have parameter types, so the arguments of the right overload are checked. If they do not fit, the pair is no objection to another name.
- Constructors and destructors agree only when the class is the same too.
- It lists one Mac function per address. Where one body serves several functions, see below.
- `source_file` is a candidate for the original translation unit. `show` prints it; nothing is moved because of it. The pairing used the files as a
  clue, so the table cannot prove them.

## How often a name is right

One source was hidden and used as judge: the library source, the headers, or functions with a unique text or constant. "Right" means the same method name.
The range is 95%, drawn by class because errors come in runs. Texts and constants do not judge functions of the 64-bit table, which used them too. All rows are in
`names/measured.tsv`; `measure` computes them again.

| Situation | Right | Range |
|---|---|---|
| 64-bit Mac pair and another Mac pairing agree | 264 of 265, 99.6% | 99-100% |
| Archive and Mac x86 agree | 443 of 452, 98.0% | 95-100% |
| One Mac pairing and the header agree | 44 of 46, 95.7% | 87-100% |
| Mac x86, unique text or constant | 61 of 64, 95.3% | 88-100% |
| 64-bit Mac pair alone | 76 of 80, 95.0% | 90-99% |
| Mac x86, similar body, alone | 88 of 93, 94.6% | 88-98% |
| Mac pairing and Lua name | 39 of 42, 92.9% | 83-100% |
| Archive pair alone | 268 of 289, 92.7% | 86-98% |
| Archive pair, another name also proposed | 33 of 40, 82.5% | 56-100% |
| Mac x86, order of calls or slots, alone | 66 of 94, 70.2% | 61-79% |
| Archive, paired in a later round | 31 of 57, 54.4% | 29-80% |
| 64-bit Mac pair by position only | 7 of 11 | too few |
| Arguments do not fit | 2 of 28 | too few |

Rarer situations have a grade with a stated reason instead of a rate (`NOTE` in `tools/nameproof/model.py`).

## Limits

- **No judge outside the Mac port knows ordinary game functions** (not virtual, not library). Where the 64-bit table and another Mac pairing agree, they
  get the rate measured elsewhere. **An ordinary function that rests on the 64-bit table alone stays "estimated" until something judges that kind directly.**
  In support of the table: of 18 first names in the table that Lua also knows, 17 have the same words,
  and in a random sample of 26 first names read against the Windows code 21 fit, none was wrong and 5 could not be decided (one reader, a model).
- 656 functions with a similar function in the Mac x86 build and a fitting class are not in the table. We estimate 88-99% right. They are "estimated" too.
- The 64-bit edition is later than the game, and one name is known to have changed for it: `RZConvertToUint32A` is `RZConvertToUintPtrA` there. A 64-bit
  name with `IntPtr` in it is therefore no objection to the name of another Mac build.
- Known errors of the 64-bit table: a small function inside a larger one (`aux_do` for `lua_dofile`), and a `GZCOM_Create...` function for the constructor.
- The judges are library code and virtual functions. Rates may be lower elsewhere, and errors that two sources share stay invisible.
- "Mac x86, similar body" and "Mac pairing and Lua name" were measured almost only on library code.
- Several situations rest on fewer than 40 cases or on a few classes.
- The reader test was small (40 functions, wrong names picked at random), and all readers were models.
- "Our source uses it" compares the method, not the class.

## One body, several functions

The linker kept one copy of functions with equal machine code, so one body can stand in the tables of unrelated classes. When it does so under another method
name, the original name is **right for one user of this body only**. The state is then `shared`: `show` lists the other users, and the name still counts as
available, but nothing is renamed because of it unless the owner decides so.

- Where the other method has no known name, its slot decides: classes of one family hold a function in the same slot (1,248 of 1,284 pairs of bodies over
  16 bytes). This is not applied to bodies over 40 bytes, which do the same job in both classes, or to `AddRef` and `Release` in classes without a name.
- A class without a name is not counted when its table is a base or a descendant of a table of the named class.
- A body that stands in tables of two named, unrelated classes under the same method name proves the method, but not the class.
- A row of the class tables that we corrected (column `fix`) no longer speaks for its old name: that name belongs to another slot, and its grade is
  `doubtful` unless something else supports it. For the measurements the archive stays as it came, because our own names helped to correct it.

## Which class a private class is: `./sc4 classvotes`

A draft declares the classes it needs under whatever name its author had: `AStr`, `G225T`, `cRZString_0046AEC0`. The address
tells more. `reconstruction/symbols.txt` binds every linker name of our sources to an address, and `work/gx/winmac.tsv` pairs
addresses with `Class::method` of the Mac build. Each paired address at which a private class declares a method is one vote
that the class is used as that real class. `./sc4 classvotes build` writes `work/gx/classvotes.tsv` (private, real, confidence,
votes, own, total, agree, dropped, rivals, addresses); `./sc4 classvotes show <private or real name>` reads it.

What a vote is worth, and what is not counted:

- **Folded bodies.** One address can serve unrelated classes ("One body, several functions" above). Not counted: `QueryInterface`,
  `AddRef` and `Release` on either side (82 addresses), operator new and delete (9), and every address that the class tables show
  in the vtables of two classes that are not base and descendant (121). 508 private classes were known by nothing else and are
  left out. This is decided from the program, not from how many classes share an address: a constructor of `cRZString` is
  declared in 81 private classes, and that is 81 strings, not a shared method.
- **Base classes.** `cGZWin::Show` called on a button votes for `cGZWin`. Votes for a class and for its bases (class tables) are
  added up for the most derived class voted for. A private class that already carries the name of a real class is never given
  another: `base` when all it votes for are bases of its name (48), `other` when not (50: bases the tables do not know, such as
  `cSC4Airplane` at `cSC4Aircraft::GetAltitude`, or wrong pairings). For a made-up name the limit stays: "is `cGZWin`" means
  "is `cGZWin`, or derives from it and none of its own methods is paired".
- **Pairings.** A vote is as right as its `winmac.tsv` row (rates above); one vote is one pairing.

On 30 December 2026: 4,101 paired addresses carry a member of ours, 6,574 private classes have a vote.

| Confidence | Classes | Meaning |
|---|---|---|
| same | 147 | carries the name it votes for |
| copy | 1,359 | the name with an address suffix |
| clear | 983 | another name; at least 2 votes for the class itself, at least 80% of all votes for it and its bases |
| chain | 46 | as clear, but one vote for the class and the rest for its bases |
| single | 3,732 | another name, one vote |
| mixed | 209 | another name, no clear vote |
| base, other | 48, 50 | carries a real name and votes for something else; the name stays |

The only test there is: classes that carry a real name, judged by their votes alone as if the name said nothing. Clear: 594 get
their own name, 4 a base, 7 another class (98%). Single: 841, 43 and 42 (91%). Chain: 24, 1 and 5. It is not an independent
test: many of those names were given from the same pairing, and a class with a made-up name is more often a base part or a helper
than one somebody already recognised. Read it as an upper bound. "agree" (our method name is the Mac one) is the same kind of
weak support: 230 of the clear classes agree in every method.

What it could feed, **not wired in** and to be decided by the owner:

- `./sc4 names evidence`: a `clear` row is a candidate for `names/classes.tsv` (a class of ours that gets the name of an original
  class), with the grade of the weakest pairing behind it; `single` is `open` at best. A class name proposed this way is as sure
  as the methods that prove it, the rule that file already has.
- `./sc4 struct adopt`: `classvotes.aliases()` gives `{real class: [private names]}` for `copy` and `clear`. With it `adopt plan`
  could also take private copies that do not carry the header's name: 20 more for `cRZString`, 35 for `cGZWin`, 47 for `cRZTimer`,
  983 private classes of 260 real classes in all. A private class under another name is often a cut-down view (three members and padding), so
  expect many of them to need `--drop-members` or to stay unequal; the object check decides, as always.

Nothing in the table was compiled or renamed. Build it again after integrations: both inputs change.

## Forwarding functions

About 2,200 functions only pass a call on to the real method. The compiler made them, nobody wrote them, so they have no name of their own. Our tools
`mkthunks.py` and `mkvtd.py` write them as templates; they keep the tool's names and are counted apart, not as generated names to be replaced.

## A choice is never final

Choosing a name closes nothing: `show` keeps listing every candidate, for and against, and the earlier choices. Three files, which only grow, hold what was known then:

- `names/chosen.tsv`: one line per rename (date, function, old and new name, best original name, situation, grade, rate, evidence version). The last line of a function counts.
  When the evidence did not hold, a line gives the old name back (grade `none` or `doubtful`); `show` then says "goes back, the evidence did not hold".
- `names/classes.tsv`: one line per class of our source that got the name of an original class (its functions, old and new name, grade). The class is as sure as the
  method that proves it. An empty original class means that an earlier claim was taken back. A suffix such as `cFoo_00401000` marks a private copy next to other definitions of the same class.
- `names/in_use.tsv`: functions that had the original name without a rename, when that was first seen (`update` adds them).

`recheck` compares all three with today's evidence and lists a function when another name is now best, ours is no longer good enough, it is now disputed, or our
source no longer has the recorded name. It never renames, and exits with 1 when it lists something. After a rename the integrator runs `struct register`, then `choose --since <git revision>`: it
reads the names from `decompiled.txt`, so it finds nothing before that. Contributors do not edit these files;
`choose <symbol>` records that you looked again and the name stays, which takes it off the list until the evidence changes again.

## Commands

    python tools/name_evidence.py show 0046AEC0            also Class::method or slot:cIGZWin:55; several at once
    python tools/name_evidence.py stats
    python tools/name_evidence.py worst --generated        original name available, ours is generated; without the option: ours is another
    python tools/name_evidence.py recheck                  chosen names that need another look
    python tools/name_evidence.py review-queue             one more piece of evidence would decide; most called first
    python tools/name_evidence.py support 0046AEC0 <Class::method> --why TEXT --cites TEXT
    python tools/name_evidence.py record --by <handle>     writes the statements of this session
    python tools/name_evidence.py check                    validates all records

`propose`, `dispute`, `retract` and `drop` work alike; `--json` prints JSON. The figures of each day are in `work/name_evidence_history.tsv`
(`update`, called by `./sc4 readme`). Rows with different `version` cannot be compared.

`update` also writes `work/name_confidence_history.tsv`, the chart of the README: for each day, how many integrated functions have a name that is proven
original, probably original, chosen without proof, contradicted by the evidence, or generated and weak. All days are judged with the evidence of today, so new
evidence changes the past too. `weight` adds up the measured rates of our names; a name without a measured rate adds nothing.

Needed: `work/reference.exe` and the package `capstone` (`./sc4 setup`). Without them the checks in the executable are left out and the tool says so;
`update` and `measure` then write nothing. The cache in `.local/names/` (10 MB) can be deleted.

## Records

Everybody may add statements in their own name, in a [clean-up pull request](../CONTRIBUTING.md#clean-up-pull-requests); merging accepts them. One session is one file, `names/records/<month>/<handle>-<hash>.jsonl`. It is never
changed: to withdraw a statement, add a `retract`. The format is in `tools/nameproof/records.py`.

- A statement counts only with `--cites`: what in the original shows it. The tool stores a hash of the function that was read.
- A `dispute` counts only with a hard reason: `args`, `type`, `opposite` or `other-symbol`.
- All readers together count as one voice for and one against. If they disagree, neither counts and the name is shown as disputed.
- Nobody submits figures or the results of script checks; the tool computes them.
