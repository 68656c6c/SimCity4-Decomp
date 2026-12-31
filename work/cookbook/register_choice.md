# Which values cl 13.10 (/O2) keeps in registers, and in which one

Use this when a near miss has the right instructions and only the registers differ (`esi` against `edi`, or a value in memory that the
original keeps in a register). It says which counts decide, so it can be worked out what the original must have had more or less of.

The rules were measured on generated functions with integers and pointers. So far they were only worked by hand on a few real functions, and
none of these matched with them, so take the result as a direction for the next form, not as proof.

A value here is a variable from one definition to the last use of that definition: a variable that is set anew without its old value being
used is a second value. Its refs are the instructions that name it, the definition included. A value competes for `esi`, `edi`, `ebx` and
`ebp` when it is live across a call.

## 1. The priority of a value

For every basic block b:

    priority(v) = sum over the blocks that name v          of  L(b) * P(b) * refs(v, b)
                - sum over the blocks v only passes through of  L(b) * P(b) * 1/2

- L(b) = 2 ^ loop depth. Loops weigh here; for stack slots (`stack_slots.md`) they do not. `if`, `else`, `switch` and `return` do not weigh.
- P(b) = the number of competing values that are named in the block. Values that only pass through it, or live only between two calls, do
  not count. A ref is therefore worth more in a crowded block.
- The length of the live range and the number of calls it crosses do not count, apart from the 1/2.
- Equal priority: first the value that is live in fewer blocks, then the one defined first. A parameter without a definition of its own
  lost its ties against a local defined before the first use of the parameter.

Examples, with `v0 = G0; v1 = G1; c();`, 8 uses of `v0`, `c();` and then `if (c()) { m uses of v1 }`:

    as written                                        v0 stays first up to m = 16    P is 2 against 1
    one more use of v0 inside the if                  up to m = 9                    P is 2 in both
    a third value named in the first block            up to m = 24                   P is 3 against 1
    while (c()) { while (c()) { m uses } } instead    up to m = 4                    L is 4, P is 1

## 2. Which register

- The highest priority first; each value takes the first free one of `esi`, `edi`, `ebx`, `ebp`. Free means that no value placed before it is
  live at the same time. When none is free the value stays in memory.
- `char`, `bool` and `unsigned char` take `ebx`, whatever their place in the order; the ints then take `esi`, `edi`, `ebp`. A second byte
  value stays in memory.
- Values that cross no call take `eax`, `ecx`, `edx` in the order of their refs, equal refs by first definition. This is weaker: 352 of 400
  functions with two or three such values. From the fourth value on `esi`, `edi`, `ebx` follow, or a value is loaded again.
- Seen once, not measured (007FC0A0): a short-lived value that is still in use while `ecx` is loaded for a call cannot be in `ecx`. When the original
  has such a value in `edx` and the draft in `ecx`, look whether the original loads the object of the next call before a store that the draft does
  first; there a local for the resource manager, set in front of the store, gave the match.

## 3. What counts as a ref

One form of each was measured, with 4, 8 and 16 uses of the other value:

| Form | Refs |
|---|---|
| store, argument, `p->x`, `p[i]`, a member call | 1 |
| virtual call `p->f()` | 2 (vtable and `ecx`) |
| `f(v, v)` | 2 |
| `v++`, `p++` | 1, beside the use |
| local = global, member or call result | definition 1 |
| `this`, a `__fastcall` argument | definition 1 (the copy out of `ecx` or `edx`) |
| stack parameter | definition 0 |
| copy `w = v` of scalars | 0, both are one value |
| constant kept in a register | definition 0, each store 1/2 |

## 4. Constants

- Across calls a constant gets a register from 4 stores or compares on, inside a loop from 2, and without a call from 2 (then `eax`).
  `push 0` and `cmp x, 0` never count; `cmp x, 5` does.
- A constant that cl considers for a register and then does not keep leaves no trace in the code but still counts in P: two calls `f(1)`
  changed the ratio of two other values from 2 to 3. So a difference in registers can come from something that is not in the listing.

## 5. What is not known

- How a value that found no register is cut into pieces, and which register a piece gets. Seen: pieces are given out after the whole values,
  and it matters whether the variable is a named one or a temporary of cl (`tvN` in the listing). This is what is left in 0079E600, 004F44C0
  and 0073EF00.
- When a constant that is already in one register is made again in another (00629210: `xor ecx, ecx` although `edx` holds 0).
- The block before the `ret`: a few misses would fit a small last block being copied into the blocks before it. Not tested.
- Floats, members of local structs and inlined class code were not generated, so nothing is known about them.

## Method

1. Give each value of the original its rank: `esi` before `edi` before `ebx` before `ebp` before memory. Only values that are live at the same
   time can be compared.
2. For each block write down L, the values named in it (that is P) and the refs, and sum them up for the values that are wrong.
3. When two values are swapped and the gap is small, look at P first: one value more or less that is named in a block moves everything named
   there and everything that passes through.
4. To measure the gap, add stores of the value to a global in the suspected block until the registers turn. This is for diagnosis only, never
   a form to keep.

Example: in 006F94F0 the list `ids` ranks below the filter by less than one ref in the block that defines `ids`. One more use of `ids` there, or one
more competing value named there that lives to the end, gives `ebx` and `ebp` as in the original. Both leave code behind, so what the original
had at that place is still open.

## How it was measured

31 Dec 2026, on about 5,500 generated functions compiled with cl 13.10 /O2. The formula was fitted on 1,300 random functions and then tested on 1,500
new ones: 5,478 of 5,553 values (98.7 %) and 1,458 of the 1,500 functions (97.2 %) are right. The rest has no explanation yet; section 5 names the
suspects.
