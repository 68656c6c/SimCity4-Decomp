//@@block 007B6AD0
struct G87_C_007B6AD0_007B6AD0 {
	virtual void d0_007B6AD0(); virtual void d1_007B6AD0(); virtual void d2_007B6AD0(); virtual void d3_007B6AD0(); virtual void d4_007B6AD0(); virtual void d5_007B6AD0(); virtual void d6_007B6AD0(); virtual void d7_007B6AD0(); virtual void d8_007B6AD0(); virtual void d9_007B6AD0(); virtual void d10_007B6AD0(); virtual int A11_007B6AD0(int *p, int *q); virtual void d12_007B6AD0(); virtual void d13_007B6AD0(); virtual void d14_007B6AD0(); virtual void d15(); virtual void d16(); virtual void d17_007B6AD0(); virtual void d18_007B6AD0(); virtual void d19_007B6AD0(); virtual void d20_007B6AD0(); virtual void d21_007B6AD0(); virtual void d22_007B6AD0(); virtual void d23_007B6AD0(); virtual void d24_007B6AD0(); virtual void d25_007B6AD0(); virtual void d26_007B6AD0(); virtual void d27_007B6AD0(); virtual void d28_007B6AD0(); virtual void d29_007B6AD0(); virtual void d30_007B6AD0(); virtual void d31_007B6AD0(); virtual void d32_007B6AD0(); virtual void d33_007B6AD0(); virtual void d34_007B6AD0(); virtual void d35_007B6AD0(); virtual void d36_007B6AD0(); virtual void d37_007B6AD0(); virtual void d38_007B6AD0(); virtual void d39_007B6AD0(); virtual void d40_007B6AD0(); virtual int A41_007B6AD0(); virtual int A42_007B6AD0(); virtual void d43_007B6AD0(); virtual void d44_007B6AD0(); virtual void d45_007B6AD0(); virtual void d46_007B6AD0(); virtual void d47_007B6AD0(); virtual void d48_007B6AD0(); virtual void d49_007B6AD0(); virtual void d50_007B6AD0(); virtual void d51_007B6AD0(); virtual void d52_007B6AD0(); virtual void d53_007B6AD0(); virtual void d54_007B6AD0(); virtual void d55_007B6AD0(); virtual void A56_007B6AD0(int x, int y); virtual void d57_007B6AD0(); virtual void d58_007B6AD0(); virtual void d59_007B6AD0(); virtual void d60_007B6AD0(); virtual void A61_007B6AD0(int x); 
	void Fin_007B6680_007B6AD0();
	bool GZOnMouseMove(int x, int y, int z);
};
#pragma code_seg(".text$007B6AD0")
bool G87_C_007B6AD0_007B6AD0::GZOnMouseMove(int x, int y, int z)
{
    A61_007B6AD0(A11_007B6AD0(&x, &y));
    A56_007B6AD0(x - A41_007B6AD0()/2, y - A42_007B6AD0()/2);
    Fin_007B6680_007B6AD0();
    return true;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
