//@@block 0058C6E0
typedef unsigned int u32_0058C6E0;
void FUN_0090cf63_0058C6E0(void*);
void FUN_0041a920_0058C6E0();
void FUN_0058be50_0058C6E0(u32_0058C6E0,u32_0058C6E0,void*);
void FUN_0058a880();
void FUN_005db590();
void FUN_0058b330_0058C6E0(u32_0058C6E0,u32_0058C6E0,void*);
void FUN_005887d0_0058C6E0(u32_0058C6E0,u32_0058C6E0,void*);
void FUN_00587ee0_0058C6E0(u32_0058C6E0,u32_0058C6E0,void*);
void FUN_00588760_0058C6E0(u32_0058C6E0,u32_0058C6E0,void*);
void FUN_005877d0();
void FUN_005b1c80();

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

struct M58_0058C6E0 { void FUN_0041a920_0058C6E0(); void FUN_0058a880(); void FUN_005db590(); void FUN_005877d0(); void FUN_005b1c80(); };
#define HT58_0058C6E0(off) { u32_0058C6E0 *h = p + (off); ((M58_0058C6E0*)h)->FUN_0041a920_0058C6E0(); if (h[1] != 0) FUN_0090cf63_0058C6E0((void*)h[1]); }
#pragma code_seg(".text$0058C6E0")
struct V58_0058C6E0 { u32_0058C6E0 q; ~V58_0058C6E0() { if (q != 0) FUN_0090cf63_0058C6E0((void*)q); } };
struct B58_0058C6E0 { u32_0058C6E0 pad[0x42]; __forceinline ~B58_0058C6E0(); };
struct C58_0058C6E0 : B58_0058C6E0 { V58_0058C6E0 v; virtual ~C58_0058C6E0(); };
C58_0058C6E0::~C58_0058C6E0() {}
inline B58_0058C6E0::~B58_0058C6E0()
{
	u32_0058C6E0 *p = (u32_0058C6E0*)this - 1;
	int *p1, *p2;
	char tmp;
	((M58_0058C6E0*)(p + 0x3f))->FUN_0058a880();
	((M58_0058C6E0*)(p + 0x3c))->FUN_005db590();
	if (p[0x35] != 0) FUN_0090cf63_0058C6E0((void*)p[0x35]);
	FUN_0058b330_0058C6E0(p[0x31], p[0x32], &tmp);
	if (p[0x31] != 0) FUN_0090cf63_0058C6E0((void*)p[0x31]);
	FUN_005887d0_0058C6E0(p[0x2e], p[0x2f], &tmp);
	if (p[0x2e] != 0) FUN_0090cf63_0058C6E0((void*)p[0x2e]);
	HT58_0058C6E0(0x29)
	FUN_00587ee0_0058C6E0(p[0x26], p[0x27], &tmp);
	if (p[0x26] != 0) FUN_0090cf63_0058C6E0((void*)p[0x26]);
	HT58_0058C6E0(0x21)
	FUN_00588760_0058C6E0(p[0x1e], p[0x1f], &tmp);
	if (p[0x1e] != 0) FUN_0090cf63_0058C6E0((void*)p[0x1e]);
	HT58_0058C6E0(0x19)
	((M58_0058C6E0*)(p + 0x16))->FUN_005877d0();
	HT58_0058C6E0(0x11)
	p2 = (int*)p[0xe];
	p1 = (int*)p[0xf];
	for (; p2 != p1; p2++)
		if (*p2 != 0) ((M58_0058C6E0*)*p2)->FUN_005b1c80();
	if (p[0xe] != 0) FUN_0090cf63_0058C6E0((void*)p[0xe]);
	HT58_0058C6E0(9)
	FUN_0058be50_0058C6E0(p[6], p[7], &tmp);
	if (p[6] != 0) FUN_0090cf63_0058C6E0((void*)p[6]);
	HT58_0058C6E0(1)
}
#undef HT58
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()









