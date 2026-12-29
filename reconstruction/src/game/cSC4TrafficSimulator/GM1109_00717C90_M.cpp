//@@block 00717C90
struct G161S_00717C90 {
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
	virtual int Get();
};
extern G161S_00717C90 *DAT_00b43d5c;
extern const double DAT_00a80990;
struct G161_00717C90 {
	char pad_0xad0[0x1c0];
	int A1c0[3], B1cc[3], C1d8[3];
	char pad_0x1e4[0x6ec - 0x1e4];
	int f6ec, f6f0, f6f4, f6f8;
	char pad_0x6fc[0x790 - 0x6fc];
	double d790, d798;
	int f7a0;
	char pad_0x7a4[0x950 - 0x7a4];
	unsigned f950;
	void F00714e60();
	bool WorkOnStartRecalc(int unused);
};
#pragma code_seg(".text$00717C90")
bool G161_00717C90::WorkOnStartRecalc(int unused)
{
	int t = DAT_00b43d5c->Get();
	d790 = DAT_00a80990;
	f7a0 = t;
	d798 = DAT_00a80990;
	for (int i = 0; i < 3; i++)
	{
		B1cc[i] = 0;
		C1d8[i] = 0;
		A1c0[i] = 0;
	}
	f950 = (f950 + 1) & 3;
	f6f0 = 0;
	f6ec = 0;
	f6f8 = 0;
	f6f4 = 0;
	F00714e60();
	return true;
}
#pragma code_seg()






