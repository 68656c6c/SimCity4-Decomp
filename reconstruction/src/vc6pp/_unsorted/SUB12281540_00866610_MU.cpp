// flags: vc6pp
struct OpDefT_00866610 { int a, b, c; void *table; int n, lo, hi, elem; };
struct OpNodeT_00866610 { OpDefT_00866610 *def; int x4, x8; int *args; int result; };

#pragma code_seg(".text$00866610")
void __cdecl OpTab_00866610(OpNodeT_00866610 *n)
{
    OpDefT_00866610 *d = n->def;
    n->result = n->args[0];
    if (n->result < d->lo)
        n->result = d->lo;
    else if (n->result > d->hi)
        n->result = d->hi;
    n->result = (n->result - d->lo) * d->n / (d->hi - d->lo + 1);
    if (d->elem == 4)
        n->result = ((int *)d->table)[n->result];
    else if (d->elem == 2)
        n->result = ((short *)d->table)[n->result];
    else
        n->result = ((signed char *)d->table)[n->result];
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
