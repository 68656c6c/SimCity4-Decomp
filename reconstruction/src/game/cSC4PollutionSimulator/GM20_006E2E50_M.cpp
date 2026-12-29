struct G20Pol { virtual void d1_a(); virtual void d2_a(); virtual void d3_a(); virtual void d4_a(); virtual void d5_a(); virtual void d6_a(); virtual void d7_a(); virtual void d8_a(); virtual void d9_a(); virtual void d10_a(); virtual void d11_a(); virtual void d12_a(); virtual void d13_a(); virtual void d14_a(); virtual void d15_a(); virtual void d16_a(); virtual void d17_a(); virtual void d18_a(); virtual void d19_a(); virtual void d20_a(); virtual void d21_a(); virtual void d22_a(); virtual void d23_a(); virtual void d24_a(); virtual void d25_a(); virtual void d26_a(); virtual void d27_a(); virtual void d28_a(); virtual void d29_a(); virtual void d30_a(); virtual void d31_a(); virtual void d32_a(); virtual void d33_a(); virtual void d34_a(); virtual void d35_a(); virtual void d36_a(); virtual void d37_a(); virtual void d38_a(); virtual void d39_a(); virtual void d40_a(); virtual void d41_a(); virtual void d42_a(); virtual void d43_a(); virtual void d44_a(); virtual void d45_a(); virtual void d46_a(); virtual void d47_a(); virtual void d48_a(); virtual void d49_a(); virtual void d50_a(); virtual void d51_a(); virtual void d52_a();  virtual void Query(unsigned iid, void *a, int *b); void GetWaterTreatmentUsedCapacity(void *a, int *b); };
#pragma code_seg(".text$006E2E50")
void G20Pol::GetWaterTreatmentUsedCapacity(void *a, int *b)
{
	*b = 0;
	Query(0x28ecf510, a, b);
}
#pragma code_seg()
