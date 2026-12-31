// flags: vc6pp
struct OpDefP_008667F0 { int a, b, c; int count; short *vals; };
struct OpNodeP_008667F0 { OpDefP_008667F0 *def; int x4, x8; int *args; int result; short *prev; };

extern char g_inited_B508E6_008667F0;

#pragma code_seg(".text$008667F0")
void __cdecl OpEdge_008667F0_008667F0(OpNodeP_008667F0 *n)
{
    OpDefP_008667F0 *d = n->def;
    for (int i = 0; i < d->count; i++) {
        if (n->prev[i] <= 0 && n->args[i] > 0)
            n->result = d->vals[i];
        n->prev[i] = (short)n->args[i];
    }
}


#pragma code_seg()
