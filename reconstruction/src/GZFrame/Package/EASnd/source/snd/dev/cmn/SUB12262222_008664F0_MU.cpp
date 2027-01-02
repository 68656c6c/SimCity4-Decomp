// flags: vc6pp
// codegen-only: the loop over args[1] to args[count - 1] as if and do-while with a pointer; with a for loop the
// compiler takes other registers.
struct OpDef_008664F0 { int a, b, c; int divisor; int count; };
struct OpNode_008664F0 { OpDef_008664F0 *def; int x4, x8; int *args; int result; };
#pragma code_seg(".text$008664F0")
void __cdecl OpScale_008664F0_008664F0(OpNode_008664F0 *n)
{
    OpDef_008664F0 *d = n->def;
    int *args = n->args;
    n->result = args[0];
    int i = 1;
    if (i < d->count) {
        int *arg = args + 1;
        do {
            n->result = (int)((__int64)*arg * n->result / d->divisor);
            i++;
            arg++;
        } while (i < d->count);
    }
}
#pragma code_seg()
