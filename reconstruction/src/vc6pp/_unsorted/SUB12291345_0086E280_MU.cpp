// flags: vc6pp
struct T { char p0[0x14]; unsigned f14; unsigned f18; unsigned f1c; char p20[4]; unsigned char b24; };
struct S { char p0[0x24]; unsigned short w24; char p26[2]; unsigned short w28; char p2a[0x104 - 0x2a]; T *f104; };
extern unsigned char g_b50a78_0086E280;
S *FUN_008695d0_0086E280(unsigned h);
T *FUN_0086e6f0_0086E280(unsigned h);
unsigned __int64 FUN_0086d8d0_0086E280(unsigned a, unsigned b);
unsigned FUN_0086d940_0086E280(unsigned __int64 v, unsigned d);
#pragma code_seg(".text$0086E280")
int SNDSTRM_requeststatus(int h, unsigned *out)
{
	out[0] = 0;
	out[1] = 0;
	out[2] = 0;
	out[3] = 0;
	if (!g_b50a78_0086E280)
		return -10;
	if (h < 0)
		return -8;
	S *s = FUN_008695d0_0086E280(h & 0xff);
	if (s == 0)
		return -8;
	T *t = FUN_0086e6f0_0086E280(h);
	if (t != 0) {
	if (t->b24 == 0) {
		out[0] = 0;
	} else {
	unsigned rate = 0;
	if (s->f104 == t) {
		out[0] = 2;
		rate = s->w24;
	} else {
		out[0] = 1;
		rate = s->w28;
	}
	unsigned __int64 v = FUN_0086d8d0_0086E280(t->f14, 1000);
	out[1] = FUN_0086d940_0086E280(v, rate);
	v = FUN_0086d8d0_0086E280(t->f18 - t->f14, 1000);
	out[2] = FUN_0086d940_0086E280(v, rate);
	out[3] = t->f1c * 1000 / rate;
	}
	} else
		out[0] = 3;
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
