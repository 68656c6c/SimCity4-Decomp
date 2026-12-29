// flags: vc6pp
struct E86_0086D7D0 { char pad[0xc0]; int ctx; char pad2[0xec - 0xc4]; void (*cb)(int); char pad3[0x104 - 0xf0]; };
extern E86_0086D7D0 *g_tbl_00b50900_0086D7D0;
#pragma code_seg(".text$0086D7D0")
void F0086D7D0_0086D7D0(int i)
{
    E86_0086D7D0 *e = &g_tbl_00b50900_0086D7D0[i];
    if (e->cb) e->cb(e->ctx);
}
#pragma code_seg()

// submitted: noratheexplora; model Claude
