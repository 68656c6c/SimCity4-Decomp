struct G20Pr { virtual void d1_a(); virtual void d2_a(); virtual void d3_a(); virtual void d4_a(); virtual void d5_a(); virtual void d6_a(); virtual void d7_a(); virtual void d8_a(); virtual void d9_a(); virtual void d10_a(); virtual void d11_a(); virtual void d12_a(); virtual void d13_a(); virtual void d14_a(); virtual void d15_a(); virtual void d16_a(); virtual void d17_a(); virtual void d18_a(); virtual void d19_a(); virtual void d20_a(); virtual void d21_a(); virtual void d22_a(); virtual void d23_a(); virtual void d24_a(); virtual void d25_a(); virtual void d26_a(); virtual void d27_a();  virtual void Fmt(const char *f, ...); };
struct G20Rn { char unknown_0x00[0x288]; int f288, f28c, f290, f294, f298, f29c; char pad_0x2a0[0x2ac - 0x2a0]; int f2ac, f2b0, f2b4, f2b8, f2bc; void GetStatsString1(G20Pr *p); };
extern const float DAT_00b4e218;
#pragma code_seg(".text$007C2D50")
void G20Rn::GetStatsString1(G20Pr *p)
{
	p->Fmt((const char *)0xabaa48, (double)DAT_00b4e218, f288, f28c, f290, f294, f2ac, f298, f2bc);
}
#pragma code_seg()
