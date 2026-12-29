// flags: vc6pp
#pragma code_seg(".text$008703B0")
struct MSSREAD_008703B0;
typedef int (*ReadFn)(MSSREAD_008703B0 *r, int n, int *out, int a, int f);
struct MSSREAD_008703B0 { ReadFn fn; int f4; char pad[0x1c - 8]; char *data; int f20; float vol; int f28; int f2c; int f30; int f34; int f38; int f3c; };
int MssReadCb_008703B0(MSSREAD_008703B0 *r, int n, int *out, int a, int f);
int fn871030_008703B0(int a);
int fn873520_008703B0(int a);
int fn8723a0_008703B0(char *p, int n);
int MssReadInit_008703B0(MSSREAD_008703B0 *r, char *data, int a)
{
	r->fn = MssReadCb_008703B0;
	r->f4 = 0;
	if (a >= 0)
		r->f20 = fn873520_008703B0(fn871030_008703B0(a));
	else
		r->f20 = -1;
	r->vol = 1.0f;
	r->f28 = 0;
	r->data = data + 6;
	r->f2c = (unsigned char)data[1] * 2;
	r->f30 = fn8723a0_008703B0(data + 2, 4);
	r->f34 = 0;
	r->f38 = 0;
	r->f3c = 0;
	return 0;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
