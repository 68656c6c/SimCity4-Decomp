# Which operand of a float product or sum cl 13.10 (/O2) loads first

Use this when a near miss has the right x87 instructions and only the operands of a product or a sum are exchanged. "First" is the operand of the
`fld`; the other one is the memory operand of the `fmul` or `fadd`. Factors of a product and terms of a flat sum follow the same order.

In plain functions the rules are reliable. They end where inlined class code gets long (section 4), and that is where most near misses of
this kind are. No function was matched with them yet; what they save is the search through spellings that cannot matter.

## 1. The order in the text does not count

`a * b` and `b * a`, and every order of `a + b + c` and `a + b + c + d`, gave the same code in all forms tried. Do not permute factors or terms.

- Brackets do count: `a + (b + c)` does `b + c` first and then adds `a`.
- cl may take out a common factor: `a*p->x + b*p->x` becomes `(a + b)*p->x`, and `a*b*c + d*a` becomes `(b*c + d)*a`.
- An operand that is itself an expression or a call is evaluated before a plain one.

## 2. Different kinds of operands

First to last, whatever the text says and wherever each was used before:

    global  >  local variable  >  parameter  >  value behind a pointer (p->x, p[i])

## 3. Two operands of the same kind

| Operands | Loaded first | Right |
|---|---|---|
| locals: scalars, and each component of a local struct on its own | the one whose first reference in the function (store or read) comes later | 309 of 309 |
| globals | the same rule | 266 of 266, not tested on new functions |
| parameters | the one declared earlier | 293 of 293, not tested on new functions |
| `p->a`, `p->b`, each read once in the function | the higher offset | 118 of 118 |
| `p->a`, `p->b`, one of them read again anywhere, also later | the one that is read once | 397 of 397 |
| both read again, both new in this statement | the lower offset | 509 of 531 |
| both read again, the newer one has the higher offset | the newer | 291 of 305 |
| both read again, the newer one has the lower offset | not known: "the newer" is right in half the cases | 152 of 307 |
| `p->a`, `q->b` behind two pointers | the higher offset; at the same offset the earlier parameter | 6 forms only |

- For locals the order of declaration, the number of uses and the last use do not count.
- "Read again" means a read that is still there late in the compiler. A second real read counts, so does the same product computed again after a
  call or in another block, and so do two branches that both hold the product and are merged later (one product is left in the code). Dead
  locals, copies of the struct, unused arguments of inline functions and the same product written twice in one block do not count.

Examples of how to read the rows of a function:

- 0073A1B0 loads the member at +0x14 before the one at +0x28 (`aspectRatio`), although both are read once in the listing, where the higher offset
  comes first. By the table the original reads +0x28 a second time in a way that leaves no code. What that was is not known.
- 005BEC20: the position sum of the first transform product comes out right when `result.position` is referenced before the turned point, so
  with `position = other.position` in the copy constructor and not with a call of `Set()`. The recorded draft uses `Set()` because it scores better
  elsewhere, and is probably wrong there.

## 4. Where the rule for locals ends

With inlined class code the rule holds for a while and then breaks:

- Functions with one or two inlined turns (matrix times vector, through references): 210 of 210 right. With a third inlined transform behind
  them: 66 right and 129 wrong, although the products in question did not change.
- Leaving out code that comes after a product can change its operands (seen with 0056AF90 cut down). So the order is not fixed when cl reads the
  product.
- Unused floats in front of the code shift the order with a period of 32: what 4, 5, 9 and 11 of them do, 36, 37, 41 and 43 do as well. In
  shorter functions 0 to 71 of them change nothing.

So the key is a number that counts values and is used modulo 32 somewhere. Which values are counted is not known. In such a function the order cannot
be worked out from the text today. That a form is right with n dead locals in front says only that the count is off, not where; such locals are
for diagnosis and never a form to keep.

Also open: in small functions with a 4 x 4 inverse and product (as in 00757650 and 00738A50) the values of row 0 rank last when the matrix is
passed by reference, also when it does not begin at offset 0 of its struct. No natural form with a reference was found in which row 0 ranks
first, as it does in 00757650.

## 5. Flat sums of integers

Seen in two functions, 006A3ED0 and 005EA610, not measured on generated code: the order of a flat integer sum can turn with an unrelated expression
elsewhere in the function that gives the same code. In 006A3ED0 `(float)log((double)x)` for `logf(x)`, a few lines behind the sum, puts its three
terms right; three orders of the sum in the text gave the same code.

## Method

1. Make sure that it is operand order at all. An address loaded before or after an `add` (005372F0), or one `mov` at another place (00468410,
   004FE050), is the scheduler, and this document does not help.
2. Name the kind of both operands (section 2). Different kinds in the wrong order: one of them is not what the draft says, for example a
   member read through a reference instead of a local copy.
3. The same kind: find in the table what must be true in the original (referenced earlier, read a second time) and look for the ordinary
   text that does this.
4. A long function with inlined vector and matrix classes: first take care that the classes and the order of the statements are right. Do not
   search through spellings of the product.

## How it was measured

31 Dec 2026, on about 6,000 generated functions compiled with cl 13.10 /O2. The counts in the table are for functions that the rule was not fitted on,
except where it says otherwise. 0056AF90 was cut down in 18 forms.
