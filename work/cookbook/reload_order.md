# The order of two reloads at the exit of a loop (cl 13.10, /O2)

Use this when everything matches except two neighbouring loads from the frame, at the back edge or the exit of a loop, that are exchanged:

    original   mov ebx, [esp+98h]      ours   mov edx, [esp+30h]
               mov edx, [esp+30h]             mov ebx, [esp+98h]

The order follows from a list of the whole function and not from the text near the loop, so permuting statements there does not help. No
function was matched with this yet: what turns the pair is known, the text the original had is not. Read it before spending more forms on such a pair.

## 1. What was reproduced

A value that is kept in memory during a loop and wanted in a register at its back edge or exit is loaded again in a small block of its own.
Two such loads at the same place have no order of their own: constants that are stored after the loop turn them. This is rare, 5 of 1,700
generated functions with one loop show it. The smallest one:

    for (i = 0; i < b; i++) { v2 = s->c + b; u(a); v3 = a + q->f; if (q->a != q->c) g19 = v2; }
    ...
    w(); h[0] = 101; h[1] = 108;

With none or one of the two constants the loads come as `s`, `b`, with both as `b`, `s`.

## 2. The model

cl sorts a list of values with a quicksort that is not stable, so values with equal keys come out in an order that depends on the whole list.

- The list holds the variables first, then the integer constants of the function in the order of their value mod 64; of two constants with
  the same remainder the newer one comes first.
- The sort takes the first element as pivot and fills the hole from the right and from the left in turn. It is not the one that orders stack slots
  (`stack_slots.md`, middle element as pivot).
- A constant is in the list when it has one ref outside the loop: a store, a compare, a call argument, or an add, and or sub to memory. A constant that
  is used twice has no effect, nor have float constants and those of shifts and multiplications.
- The two loads have equal keys. The keys and places of the other variables were fitted, not derived.

How far this goes: on the function above the model gives 1,496 of 1,500 new sets of constants right. On five other functions the same fit gives only
65 to 91 %, where chance gives 52 to 60 %. So it is not general: either the fit was not finished or a part of the model is missing.

## 3. What does not matter, and variable numbers

Texts that give the same machine code gave the same order in all of about 280 large functions: order of declaration, dead locals, one counter or
several, named values, helpers, nesting, `!= 0`, the type of a constant.

There is one exception. Variables have numbers, given in blocks of 32; the numbers of the `tvN` temporaries in a compiler listing show them. When a
block is full, the later numbers jump by 32, and that can turn a pair:

- 0065C6B0 matched with one counter instead of three: the code of the rest is the same, and all later `tv` numbers moved by exactly 32.
- 007551C0 matched with a helper in place of the local `axis`: the numbers moved by 39.

That the jump is the cause in these two is inferred, not shown. Plain dead locals take no number, so trying a form with n of them tests nothing.
Named copies that leave no code and are passed to an inline function do take one.

## 4. Real functions

Constants were added for diagnosis only; none of these forms is one to keep.

- 00726BF0: one new constant is enough when its value mod 64 is 44 to 63, or when it is 2. The original had one more entry in that part of the list, or
  something that acts like it.
- 00468410: two new constants inside the cell loops turn the pair, one does not, and their values do not matter. This is a threshold on the
  count, which the model does not predict.
- 00781C90: constants before or in the third income header turn it, constants behind the pair do not.
- 0047CF90: neither constants nor numbers move its 6 rows. It is another kind of residue.

## 5. What is not known

- What the key is made of, and where the list is cut off.
- Why the constants of the loop itself count in some functions only.
- Whether 00468410 and 00781C90 have the same cause as 00726BF0.

## 6. A single `mov` in the wrong place: windows of 32

Another kind of residue with a similar cause. Seen in one function (004FE050) over about 20 texts, not measured on generated code.

An integer instruction that is free to move goes up to the start of a window of 32 of cl's own instructions, counted from the start of the block. One more
internal instruction in front of it moves it by one place.

- Each of these adds one: `2.0f * (a * b)` for `a * b * 2.0f`, `(float)sin(x)` for `sinf(x)`, `(float)cos(x)` for `cosf(x)`.
- These add none: an `angle * -0.5f` turned round, an enumerator for a constant, accessors, a helper for two statements.
- Use: count by how many places the `mov` is off, and choose spellings in front of it that add as many. Take the same number off behind it, so that the
  later windows of the block stay where they were (the sum is 0 modulo 32).
- Such a spelling is known only from the bytes. Mark it `codegen-only` in the source.

## Method

1. Compare the `tvN` numbers of the listing for two texts that you believe to be equal. A form that moves them by a block of 32 is a real test; one
   that leaves the code and the numbers alone is not.
2. Look for ordinary text that changes how many variables there are: one counter for several loops, a helper in place of a local.
3. To learn where in the list the pair turns, store one constant with a chosen value mod 64 at some place. The result says whether an entry is
   missing in the draft, and roughly which one.
4. If neither gives a natural text, write down what turned the pair and stop. 18 ordinary texts for 00468410 and 18 for 00726BF0 did not turn it.

## How it was measured

31 Dec 2026, on generated functions compiled with cl 13.10 /O2: all 154 orders of 0 to 5 constants, 2,500 random sets to fit the model and 1,500
new ones to test it, with values up to 4,095 and up to 18 constants.
