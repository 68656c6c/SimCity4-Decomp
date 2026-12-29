# Notes from removed declarations

Remarks that stood beside declarations nothing used, by address. They come from earlier drafts and are unproven.
The names are in `from_removed_declarations.tsv`.

## Calling conventions

| Address | Note |
|---|---|
| 0067C2B0 | trims trailing zeros of a text; also takes the length, in eax |
| 0089883F | flags getter, fastcall |
| 0089C808 | `sfnt_InitDefaults`: argument in a register |
| 0089FCCE | `T1Interp`: built with /GL |
| 008976A4 | frees a holder; called with a member as `this` |
| 008B19D0 | object in eax |
| 0091A1A6, 0091A497 | file-static, cdecl |
| 0091AF61 | converts a cIGZString to a wide string; file-static, argument in edi |
| 0095E6F0, 0095F9B0, 009647FB | window property dumpers, stack convention |
| 009613EE | window property dumper, register convention |

## STLport and string code kept out of line

| Address | Note |
|---|---|
| 0040E490 | `vector<cIGZSystemService *>::erase(first, last)` in cGZFramework; also called on a string at `this` + 0xD8 |
| 00408B90, 00408BE0 | cRZString destructors: the first stores the vptr, the second only frees |
| 004522F0 | `push_back` of a vector of cRZString |
| 00462F00 | copy constructor of a `vector<uint32_t>` |
| 0049D0C0 | `resize(n)` of `vector<wchar_t>`, the copy in the game code |
| 00578390 | default constructor of cRZString |
| 007EBD30 | `vector<cIGZSystemService *>::push_back` in cGZFramework |
| 0096EDF7 | `vector<void *>::swap`, used on the body of a string |

## Interfaces, keys and singletons

| Address or id | Note |
|---|---|
| 009396D8 | property map of the hit resource factory, keys 0xEBFEE345 and 0xEBFEE349 |
| 00939750 | the same, keys 0x0B8D821A and 0x0B9EB87E |
| 009402A1 | the same, key 0xA3CD96CF |
| 0094048B | the same, key 0x7B1ACFCD |
| 0094002A, 009407F4 | string value of these maps: destructor, constructor from a string |
| 0096E773 | constructor of a counted reference; adds a reference, no null check on release |
| 0xC56B8F08 | interface of a readable resource; slot 55 (+0xDC) rewinds it |
| 0xAB79E31C | interface of a child object of the sound system |
| 0x8A09F5F5 | cISC4Advice; its methods in the order of the vtable at 00A808B8 |
| 004496C0, 004495C0 | constructor and destructor of the resource service pointer |
| 008E0100 | flushes pending primitives (Direct3D driver) |
| 00932F06 | builds the CRC tables once |
| 00A90B18, 00A90B00 | vtables of cQueryOccupantFilter |
| 00B09588 | block allocator: ring of nodes (next, prev, data, count) |
| 00B17A14, 00B17A04, 00B179F4 | pools of the record objects of the packed file |
| 00B43CEC | manager singleton used by cSC4CitySituationAdvice |
| 00B43D5C | date service; `GetCurrentDate` at +0x1C |

## Layouts

| Class or function | Note |
|---|---|
| 0050C1D0 (automata manager) | record table at +0xA18, stride 0x6C; random number generator at +0x50 |
| 00510040 | fills a hash set whose size is at +0x10 |
| 00586900 (cSC4EffectMaps) | destroys members at +4 (0090D990), +0x14 (004638B0) and +0x4C (008011F0) |
| cRZRadio | cIGZRadio at +0x1C, message sink at +0x20 |
| disk radio station | song object at +0x40 |
| voice of the fresh cell player (00945AAF) | slot 0x50 takes three arguments on the interface that `Stop` uses |
| Direct3D driver (GfxDriverDD2) | member like a cRZString at +0x88 |
| cSCLua (class id 0x2BD13FB4) | Lua registry sub-object at +8 |
