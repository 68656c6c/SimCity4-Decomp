# Rules with a mechanical fix: `./sc4 struct tidy`

Three script rules say their fix is mechanical. `tidy` applies them without a reader, and writes a source only when the rewrite is
proven. It finds its places with the detector of the rule and counts what it resolved with the same detector.

    ./sc4 struct tidy plan markers          what would change, what stays and why; changes nothing
    ./sc4 struct tidy run markers --text-only     write what the text alone proves (no build container needed)
    ./sc4 struct tidy run pads --limit 20 --spread     a sample over all folders first
    ./sc4 struct tidy run unused --folder game/cGDriver/
    ./sc4 struct tidy show pads             verdicts and reasons of the runs so far

`markers`, `pads` and `unused` stand for the rules `note-tool-marker`, `pad-false-offset` and `decl-unused`. Options of `run`:
`--batch`, `--jobs`, `--limit`, `--spread`, `--retry` as in `struct adopt`; `--text-only`, `--all-markers`, `--trust-layout`,
`--with-named` below.

Nothing here was compiled when the tool was written: there was no build container. The figures below come from `plan` on the
tree of 30 December 2026 and from the tests, where a stand-in gives the verdicts. How many rewrites stay EQUAL is not known before
a run; start each pass with `--limit 20 --spread`. `./sc4 struct verify` and a full build stay the authority.

## What each pass does, and its proof

**markers.** The lines `// submitted:`, `//@@block`, `// merge-into:`, `// merge-vas:` and the banner
`---- generated vtable types` (with its closing banner) are deleted, whole lines only. The compiler then sees the same text but
for line numbers, and that is checked, not assumed: with the comments blanked by the project's scanner (`tools/structnotes/cxx.py`),
the new code must be the old code without the cut lines, byte for byte. A file where that does not hold is refused. A marker next
to code on its line, or on a line that is continued with a backslash (or follows one), stays. Such a rewrite is written without a
compile (verdict SAME CODE). A source that reads line numbers after the first cut line (`__LINE__`, any name with `assert` or
`verify` in it, a macro of the file or of `reconstruction/include` built on those) goes through the object check.

**pads.** `pad_0xad...` becomes `unknown_0xNN`, NN the offset of the member in its type. Offsets come from the layout code of
`tools/semnames/scan.py` (its preprocessor reads the included project headers). A member is renamed only when nothing before it
is unknown: see the list below. Names of the same family that the detector misses because they have a letter in the digits
(`pad_0xad1b0`) are renamed too. Where the name is used (`p->pad_0xad`), the uses follow when one type in the file declares it;
otherwise it stays. A name is not in the object, so equal objects say nothing about the offset. `run` therefore checks twice: first
a text with a line behind each type that does not compile unless the member is where its new name says,

    struct sObj { int a; char unknown_0x04[4]; }; typedef char sc4_tidy_0[(unsigned)&((sObj *)0)->unknown_0x04 == 0x04 ? 1 : -1];

(on the line of the closing `;`, so no line number moves), then the text that will be written. Both must be EQUAL. A source that
fails the first is logged as OFFSET NOT PROVEN with the compiler's line: a wrong offset, or a private member the line may not
name. `--trust-layout` leaves the first check out. Whether cl 13.10 takes this form of the line everywhere is not tested; if a
sample shows OFFSET NOT PROVEN for every source, the form of the line is wrong, not the offsets.

**unused.** Prototypes and types whose name occurs once in the file are deleted, then what became unused by that, until the
detector names nothing (eight rounds at most). A comment behind a declaration on its line goes with it, and one in front of it
on its line; comments on other lines stay. The proof is the object check.

An unused type that carries names stays, and `plan` lists it with its names. The object check cannot see what such a type is
worth: in a tester's sample of 20 sources the objects stayed equal while 80 types were deleted, 74 of them with named members
or named virtual slots (`cISC4AutomataScriptSystem_VT` with `GetAutomataGroupMap`, `cFileBrowserField` with `font`, `colors`,
`alignment`). A type stays when one of its members, virtual slots, function-pointer slots, nested types or enumerators has a
name that is not a filler. Filler names are defined once, in `tools/structnotes/cxx.py`: `FILLER` is what `./sc4 ifaces` takes
for a filler slot (`vfn_0x30`, `Slot12`, `Unused7`, `v12`), and `filler_member` adds the forms of data members (`pad_0xad`,
`unknown_0x1c`, `unk_4`, `field_0c`, `gap18`, `m0c`, `pad`, `reserved`, `vptr`); an address at the end of a name
(`Slot12_009BD610`) is not part of it, and the type's own name is no name. What a kept type uses stays with it, since it is
then in use. `--with-named` (for `plan` and `run`) deletes these types too, as the pass did before. The detector still counts
a kept type, so it stays in `./sc4 review` until a reader decides.

The object check is the one of `./sc4 struct check`, run the way `./sc4 struct adopt` runs it and with its helpers: the rewritten
text is compared with HEAD without being written, a source is written only on EQUAL and only when the file still holds the bytes
the rewrite was made from, a rewrite that gives an address a new linker name is not written, sources the compiler dropped are
compiled again without the one that stopped it. No other file is touched, so a run can be stopped anywhere. Verdicts go to
`.local/structural/tidy/<rule>.tsv`.

## Figures of 30 December 2026 (`plan`, nothing written)

Sources of third parties (`origin:` line) are left out, as the index leaves them out.

| pass | places the detector finds | a run would resolve | stays |
|---|---|---|---|
| markers | 10,187 in 8,584 sources | 10,149 in 8,561 sources by the text alone; 11 in 6 sources through the object check | 27 |
| pads | 5,712 in 3,819 sources | 5,359 in 3,704 sources, if the checks hold | 353 detector places (525 names with those the detector misses) |
| unused | 15,324 declarations in 490 sources | 13,361 in 384 sources, if the objects stay equal | 1,963 |

(`work/struct_places.tsv` counts one issue per source for `decl-unused`, hence 490 there.)

What stays:

- markers, 27: a `//@@block <address>` line that is the only place where the file names that address (see the readers below).
- pads: 377 in a type with more than one base (the layout code is not reliable there: where the old name carries a full offset, it
  agrees with it in 43 of 275 such members, against 386 of 436 with one base or none, and in the four of those 50 that were read the
  name was wrong, not the layout); 93 after a member or base of unknown size; 33 in a file with `#pragma pack` or
  `__declspec(align)`; 11 in a type where another member named after its offset (`pad_0x94`) is not at that offset by this
  layout; 5 names that are used and declared in more than one type, and 3 uses of them; 3 in an unnamed struct or union. Also not renamed: after a
  bit-field or a pointer to member, a virtual base, a template, a name a macro writes, a `pad_0xad` that is no member.
- unused, 1,963: 1,753 types in 356 sources that carry names (above; with `--with-named` they go too, which gives the earlier
  figure of 15,114 in 488 sources), and 210 declarations inside an `#if` block (the check compiles one branch only). The pass
  still deletes 187 types: those with filler names only, or with no member at all.

## Who reads the markers

| reader | what it reads | after the pass |
|---|---|---|
| `tools/tumerge.py` `vas_of` | the addresses a base file holds: `code_seg` lines, `// @place` lines and `//@@block <address>` lines of the integrated source a function is merged into | In 27 sources a `//@@block` line is the only one that names its address (a stray line of a merged file, most often). Without it tumerge would check the merged file for one address less and could take a new file to carry all base functions when it does not. Those lines stay by default; `--all-markers` deletes them. Everywhere else `vas_of` gives the same set before and after: the pass calls tumerge's own function for this, and a test holds it to that. |
| `tools/pkt.py` (wrong-code lint) | `//@@block <VA>` in the best draft under `dec/`, not in `reconstruction/` | Not touched. Without the line it already lints the whole file. |
| `tools/sc4.py` `integrate` | `// merge-into:` and `// merge-vas:` of files under `submissions/` | Not touched: the pass works on `reconstruction/src` only. |
| `tools/share.py` `_SUB` | a pattern for `// submitted:` that nothing uses | Nothing. |
| `tools/structwork/lost.py` | classes these lines as tool comments, so `struct check` does not list them as lost text | Nothing: this is the same judgement. |
| `work/gx/bt.py`, `sibxfer.py`, `mkbig.py`, `vtypes.py` | write or strip the lines in drafts and batch files under `dec/`; `mkbig.py` (with `TYPES=1`) looks for the banner in a seed draft before adding the generated types | Not touched. A draft seeded from a tidied integrated source no longer has the banner, so `TYPES=1` would add the generated types to it a second time. |

The name of the submitter stays in `submissions/` and in the git history.

## Keeping new markers out

`submit` writes the lines into the file under `submissions/`, and intq2 copies that file into `reconstruction/src`
(`shutil.copy(it.src, dest)`, twice in `tools/intq2.py`). Proposed, not done: replace each copy by

    open(dest, 'w', encoding='latin-1', newline='').write(re.sub(r'(?m)^(?://@@\w+|// submitted:|// merge-(?:into|vas):)[^\n]*\n', '', open(it.src, encoding='latin-1', newline='').read()))

It must be tried with a full build first: the object was built from the text with the lines, so a source that reads line numbers
changes with it (6 of 8,567 do today), and the 27 `//@@block` lines above show that a merge can depend on one.
