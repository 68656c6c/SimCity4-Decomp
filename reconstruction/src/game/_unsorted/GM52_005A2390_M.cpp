struct G52_E_005A2390 { char unknown_0x00[0x14]; void D_005a23d0(int f); };
struct G52_005A2390 {
    G52_E_005A2390 *b;
    G52_E_005A2390 *e;
    void Go();
};
void RZSTLFree(void *block);
#pragma code_seg(".text$005A2390")
void G52_005A2390::Go()
{
    G52_E_005A2390 *p = b;
    G52_E_005A2390 *l = e;
    for (; p != l; ++p)
        p->D_005a23d0(0);
    if (b)
        RZSTLFree(b);
}
#pragma code_seg()
