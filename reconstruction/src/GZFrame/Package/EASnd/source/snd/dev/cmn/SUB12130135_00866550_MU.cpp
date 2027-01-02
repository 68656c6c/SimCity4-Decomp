// flags: vc6pp
struct OpDef_00866550 { int a, b, c; int count; int n; };
struct OpNode_00866550 { OpDef_00866550 *def; int x4, x8; int *args; int result; };

#pragma code_seg(".text$00866550")
void __cdecl OpMul_00866550_00866550(OpNode_00866550 *n)
{
    OpDef_00866550 *d = n->def;
    int v = n->args[1] * n->args[0];
    if (v > d->count) n->result = d->count; else n->result = v;
}




#pragma code_seg()
