struct G76W_00794260_00794260 {
	 virtual void d0_00794260(){} virtual void d1_00794260(){} virtual void d2_00794260(){} virtual void d3_00794260(){} virtual void d4_00794260(){} virtual void d5_00794260(){} virtual void d6_00794260(){} virtual void d7_00794260(){} virtual void d8_00794260(){} virtual void d9_00794260(){} virtual void d10_00794260(){} virtual void d11_00794260(){} virtual void d12_00794260(){} virtual void d13_00794260(){} virtual void d14_00794260(){} virtual void d15(){} virtual void d16(){} virtual void d17_00794260(){} virtual void d18_00794260(){} virtual void d19_00794260(){} virtual void d20_00794260(){} virtual void d21_00794260(){} virtual void d22_00794260(){} virtual void d23_00794260(){} virtual void d24_00794260(){} virtual void d25_00794260(){} virtual void d26_00794260(){} virtual void d27_00794260(){} virtual void d28_00794260(){} virtual void d29_00794260(){} virtual void d30_00794260(){} virtual void d31_00794260(){} virtual void d32_00794260(){} virtual void d33_00794260(){} virtual void d34_00794260(){} virtual void d35_00794260(){} virtual void d36_00794260(){} virtual void d37_00794260(){} virtual void d38_00794260(){} virtual void d39_00794260(){} virtual void d40_00794260(){} virtual void d41_00794260(){} virtual void d42_00794260(){} virtual void d43_00794260(){} virtual void d44_00794260(){} virtual void d45_00794260(){} virtual void d46_00794260(){} virtual void d47_00794260(){} virtual void d48_00794260(){} virtual void d49_00794260(){} virtual void d50_00794260(){} virtual void d51_00794260(){} virtual void d52_00794260(){} virtual void d53_00794260(){} virtual void d54_00794260(){} virtual void d55_00794260(){} virtual void d56_00794260(){} virtual void d57_00794260(){} virtual void d58_00794260(){} virtual void d59_00794260(){} virtual void d60_00794260(){} virtual void d61_00794260(){} virtual void d62_00794260(){} virtual void d63_00794260(){} virtual void d64_00794260(){} virtual void d65_00794260(){} virtual void d66_00794260(){} virtual void d67_00794260(){} virtual void d68_00794260(){} virtual void d69_00794260(){} virtual void d70_00794260(){} virtual void d71_00794260(){} virtual void d72_00794260(){} virtual void d73_00794260(){} virtual void d74_00794260(){} virtual void d75_00794260(){} virtual void d76_00794260(){} virtual void d77_00794260(){} virtual void d78_00794260(){} virtual void d79_00794260(){} virtual void d80_00794260(){} virtual void d81_00794260(){} virtual void d82_00794260(){} virtual void d83_00794260(){} virtual void d84_00794260(){} virtual void S85_00794260(int a, int b);
	 virtual void d86_00794260(){} virtual void d87_00794260(){} virtual void d88_00794260(){} virtual void d89_00794260(){} virtual void d90_00794260(){} virtual void d91_00794260(){} virtual void S92_00794260();
	char pad_0x4[0xd8 - 4];
	bool rs, mv; unsigned char f_da;
	int f_dc;
	char pad_0xe0[0xec - 0xe0];
	int f_ec;
	bool B_0099BE0A_00794260();
	bool Cur_00794260() { return f_dc == 0 ? rs : mv; }
	void C_0099BE1E_00794260();
	void SetResizingAndMoving(bool a, bool b);
};
#pragma code_seg(".text$00794260")
void G76W_00794260_00794260::SetResizingAndMoving(bool a, bool b)
{
	mv = b;
	rs = a;
	if (!B_0099BE0A_00794260()) return;
	if (f_dc == 0) { if (rs) return; } else { if (mv) return; }
	f_da = 0;
	f_dc = 0;
	C_0099BE1E_00794260();
	if (f_ec) {
		f_ec = 0;
		S85_00794260(0, 0);
	}
	S92_00794260();
}
#pragma code_seg()

