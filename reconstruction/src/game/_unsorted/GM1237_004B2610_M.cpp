void RZSTLFree(void *block);
struct G50L_004B2610 { void Clear(); };
struct G50M_004B2610 { void *buf; char pad_0x60[0x68 - 0x60]; G50L_004B2610 list;
  ~G50M_004B2610() { list.Clear(); if (buf) RZSTLFree(buf); } };
struct G50N_004B2610 { char unknown_0x00[0x5c]; G50M_004B2610 m; };
#pragma code_seg(".text$004B2610")
void __stdcall G50_004B2610(G50N_004B2610 *p)
{
    p->m.~G50M_004B2610();
    if (p) RZSTLFree(p);
}
#pragma code_seg()





