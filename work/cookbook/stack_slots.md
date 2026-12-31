# How cl 13.10 (/O2) gives stack slots

Use this when a near miss has the right instructions and only the places of locals in the frame (`[esp+N]`) differ.
It explains the shares and the order of the slots, so the grouping of the original can be worked out before anything is compiled.
Declaration order has no effect on slots: do not permute declarations.

A variable here is one symbol: a scalar, a whole struct or array, or a temporary (named or not). Its refs are the instructions that
name its slot in the finished code; count them in the listing of the original.

## 1. Which variables share a slot

Take the variables in this order: size ascending, then refs descending, then last use, earlier first. Each one goes into the newest
existing slot (slots in order of creation) that

- holds no variable that is live at the same time, and
- is at least half its size (size <= 2 * present size of the slot; the slot then grows).

Otherwise it opens a new slot. Neither the order of declaration nor the first use matters. In the examples `C8`, `A12` and `B20` are
structs of 8, 12 and 20 bytes, and the address of every variable is passed to a function:

    { int i; }   { C8 k, l; }             i+k | l        8 bytes may join 4
    { int i; }   { A12 a; int z; }        i+z | a        12 bytes never join 4
    { A12 a; }   { B20 b; C8 k; }         k+a | b        k comes first, a joins it, b is left alone
    { B20 b; }   { A12 a; C8 k; }         k | a+b

What follows from it:

- An object that stands alone although it could share, or that shares with bigger ones, shows its size. In 004D4140 the last cell lies
  with the 12 byte vectors and not in a free 4 byte slot, so it has 12 bytes and not 8.
- When a variable "should" have joined a newer free slot and did not, the two are live at the same time in the original (a wider scope),
  or they belong to one object.

## 2. Where the slots lie

- The variables of the frame together take 128 bytes or less: the slots lie in order of creation (section 1), from the lowest address,
  so 4 byte slots come first, then 8, 12 and so on.
- More than 128 bytes: the slots are sorted by density, highest first, so that short displacements serve most. Density is the refs of the
  whole slot divided by its size. Slots of equal density are not in order of creation: the sort is the quicksort of Kernighan and
  Ritchie with the middle element as pivot, which mixes equal elements. This repeats it:

      def order(slots, density):          # slots in order of creation
          a = slots[:]
          def sort(left, right):
              if left >= right:
                  return
              middle = (left + right) // 2
              a[left], a[middle] = a[middle], a[left]
              last = left
              for i in range(left + 1, right + 1):
                  if density(a[i]) > density(a[left]):
                      last += 1
                      a[last], a[i] = a[i], a[last]
              a[left], a[last] = a[last], a[left]
              sort(left, last - 1)
              sort(last + 1, right)
          sort(0, len(a) - 1)
          return a

  For example a big array and `int v0` to `v4` with one use each come out as v2 v3 v1 v4 v0 and then the array.

What follows from it:

- Densities that do not fall along the frame of the original: the neighbouring slots are members of one object. In 0062EEB0 `bottom` (8 refs,
  4 bytes), `center` (13 refs, 12 bytes) and `top` (6 refs, 4 bytes) lie in this order. Three locals cannot give it; one object of 20 bytes
  with 27 refs does.
- A swap of variables with equal refs comes from the number and the refs of all slots, not from the two. In 00826B80 five temporaries came
  into the right order when two other variables got one more store in the source.
- The refs that cl counts can be one higher than in the finished code, because stores that are merged later count too: `case 8: return 4;
  case 9: return 4;` counts one more than `case 8: case 9: return 4;`.

## 3. When a variable is live

- Address never taken: from its definition to its last use.
- Address taken, or passed by reference: through its whole scope. Such variables of one block never shared a slot.
- An object declared at the top level of the function shares with nothing later. In 0062EEB0 the struct at the top level, and not inside the
  `if` block, keeps `texCoords` out of its slot.
- Inlined helpers with references to locals extend nothing when cl sees through them.
- Seen once, not measured: a local whose address may be in a pointer that lives on (`building = occupant` in 004D4140) stays live after its
  block.

## 4. How refs are counted

Measured on generated functions:

- Loops do not weigh: a ref at loop depth 1 or 2 counts as one (33 functions). With equal counts the earlier last use comes first, as in
  section 1.
- A computed float that is stored and used at once counts one more than the listing shows, because `fst m` is a store and a load that are
  merged later: in `float a = x * y; f(1.0f / sqrtf(a)); g(a);` the listing shows 2 refs of `a` and cl counts 3. A float returned by a call
  counts what the listing shows (25 functions for both). So in a frame above 128 bytes a slot with an `fst` may lie one place further in
  front than its visible refs explain.

Seen in single functions, not generated:

- Not every `fst` hides a ref: `fst m; fstp n`, one value stored to two places, does not (005ACA30, 0073EF00).
- A variable used in two places, such as one `int count` for two loops, is one entry with the sum of its refs, which moves it forward in the
  order (00651560: the count of the tiles and of the found poles must be one variable with 5 refs).
- A second name for the same value (a common value that cl makes itself, `tvN` in the listing) takes the uses away from the named variable.
- An uninitialised local whose address is passed inside a loop shares with nothing in the loop. One that is set first (`first = 0`) is live
  only in its block (00650840).

Example: in 00650840 the squared length lies in the newer of two free slots, so it was placed after the temporaries with 2 refs and must
have 2 itself; the draft gave it 3. `scale = LengthSquared(delta); lengthSquared = scale; scale = 1.0f / sqrtf(scale);` stores it by a copy,
which counts 2, and matches. The copy the other way round (`lengthSquared = ...; scale = lengthSquared;`) counts 3.

## 5. Replay by hand

List the variables of the draft by size, refs and last use, and note for each slot which variables it conflicts with. Section 1 with the
counts of section 4 must first give the slots of the draft; then look for the change that gives those of the original. For 00650840 and
00651560 the replay gave every group of the draft and left one possible change.

## Method

1. Make the compiler listing of the draft (`/FAs`) and note for each variable its slot, and the slot it has in the original by aligning the
   instructions.
2. Count the refs of each slot in the original. When the frame is above 128 bytes, check that the densities fall. Where they do not, join
   neighbours into one object or look for a store that was merged away.
3. Replay section 1 on the groups of the original. For each variable that did not take the newest free slot, its size, its scope or its refs
   differ from the draft.
4. Equal densities: try the groupings and refs with the function above and keep the solution whose last uses are in natural order. For 00826B80
   this gave "six plain scalars, both sizes with one more store" before anything was compiled.
5. Then change the source and compile.

## How it was measured

31 Dec 2026, on 450 generated functions with straight blocks and no loops, compiled with cl 13.10 /O2. The sharing rule gives all 450 right.
The order is right in all 441 frames up to 128 bytes and in all 9 above, so the rule for large frames rests on few cases. Three functions
were then matched with it: 004D4140, 0062EEB0 and 00826B80. Section 4 was measured the same day on 58 more functions, 33 of them with loops;
00650840 was matched with it.
