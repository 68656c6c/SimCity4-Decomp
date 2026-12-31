// flags: vc6pp
// Miles Sound System (statically linked AIL code, /O2; names inferred).
// Driver table at 0xB52A78: 0x50-byte entries.
#include <stddef.h>

typedef unsigned char u8_008706E0;
typedef unsigned short u16_008706E0;
typedef unsigned int u32_008706E0;

struct MssBlk_008706E0
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	u16_008706E0 w18;
	u8_008706E0 b1a;
};

struct MssDrv_008706E0
{
	u8_008706E0 pad[0x30];
	int f30;
	int f34;
	int f38;
	int f3c;
	MssBlk_008706E0 *f40;
	MssBlk_008706E0 *f44;
	MssBlk_008706E0 *f48;
	MssBlk_008706E0 *f4c;
};

extern MssDrv_008706E0 *gMssDrv_008706E0;      // 0x00B52A78 (array)
extern u8_008706E0 gMssB5288E_008706E0;        // 0x00B5288E
extern u8_008706E0 gMssB50A7F_008706E0;        // 0x00B50A7F

int __cdecl FUN_00873880_008706E0(void *p, int a, int b, int c);


#pragma code_seg(".text$008706E0")
typedef int (__cdecl *MssReadFn)(void *, int, int, int, int);
int __cdecl FUN_008706e0_008706E0(MssBlk_008706E0 *o, int a, int b, int c)
{
	int r;
	void *cb = (void *)o->f8;
	if (cb)
	{
		r = (*(MssReadFn *)cb)(cb, a, c, b, o->b1a);
		if (r <= 0)
			return r;
	}
	else
		r = a;
	FUN_00873880_008706E0((char *)o + 0x1c, r, b, c);
	return r;
}


#pragma code_seg()
