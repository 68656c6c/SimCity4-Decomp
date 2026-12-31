struct G110O_007A04A0 { virtual void v0(); virtual void v1(); virtual void Rel(); };
struct G110R_007A04A0 { G110O_007A04A0 *p; void Clear() { if (p) p->Rel(); } };
void RZSTLFree(void *block);
struct G110_007A04A0 {
    char unknown_0x00[0xc];
    void *f0c;
    char unknown_0x10[4];
    void *f14;
    void *f18;
    char unknown_0x1c[8];
    G110R_007A04A0 f24;
    G110R_007A04A0 f28;
    void M();
    void B_005E95C0();
};
#pragma code_seg(".text$007A04A0")
void G110_007A04A0::M()
{
    f28.Clear();
    f24.Clear();
    if (f18) RZSTLFree(f18);
    if (f0c) RZSTLFree(f0c);
    B_005E95C0();
}
#pragma code_seg()
