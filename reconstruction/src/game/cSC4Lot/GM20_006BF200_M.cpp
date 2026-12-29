struct G20Lot { virtual void d1_a(); virtual void d2_a(); virtual void d3_a(); virtual void d4_a(); virtual void d5_a(); virtual void d6_a(); virtual void d7_a(); virtual void d8_a(); virtual void d9_a(); virtual void d10_a(); virtual void d11_a(); virtual void d12_a(); virtual void d13_a();  virtual void SetFlag(int c); char pad_0x4[0x79 - 4]; signed char flag; void PostCityInit(); };
#pragma code_seg(".text$006BF200")
void G20Lot::PostCityInit()
{
	signed char c = flag;
	flag = 0;
	SetFlag(c);
}
#pragma code_seg()
