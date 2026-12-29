//@@block 004C3E10
struct G { virtual int d0(); virtual int d1(); virtual int d2(); virtual int d3(); virtual int d4(); virtual int d5(); virtual int d6(); virtual int d7(); virtual int d8(); virtual int d9();  virtual int Get(int *l, int *o); };
extern G *DAT_00b43d28;
float F3b10(int a, int b);
char F3ca0(int a, int b, float f);
#pragma code_seg(".text$004C3E10")
char F3e10(int a, int b, int c)
{
	if ((char)c) {
		int l;
		float f;
		l = 0;
		c = 0;
		DAT_00b43d28->Get(&l, &c);
		f = F3b10(l, c);
		return F3ca0(a, b, f);
	}
	return 1;
}
#pragma code_seg()




