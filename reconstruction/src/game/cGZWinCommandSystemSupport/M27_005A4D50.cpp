typedef unsigned int u32;
#define P(p,o) (*(u32*)((char*)(p)+(o)))
#define VT(o,off) ((*(void***)(o))[(off)/4])
#define V0(o,off) ((int(__fastcall*)(void*,int))VT(o,off))((void*)(o),0)
#define V1(o,off,a) ((int(__fastcall*)(void*,int,int))VT(o,off))((void*)(o),0,(int)(a))
#define V2(o,off,a,b) ((int(__fastcall*)(void*,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b))
#define V3(o,off,a,b,c) ((int(__fastcall*)(void*,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c))
#define V4(o,off,a,b,c,d) ((int(__fastcall*)(void*,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d))
#define V5(o,off,a,b,c,d,e) ((int(__fastcall*)(void*,int,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d),(int)(e))
#define V6(o,off,a,b,c,d,e,f) ((int(__fastcall*)(void*,int,int,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d),(int)(e),(int)(f))
void FUN_005a4e20();
void FUN_005e5620(u32);
void FUN_005a61b0();
extern "C" { void free(void*); void* malloc(unsigned); }

void __fastcall FUN_005a4e20(u32 *p);

#pragma code_seg(".text$005A4D50")
u32 FUN_005a4d50() { return 0x2a5118ad; }


#pragma code_seg(".text$005A4DE0")
u32 __fastcall FUN_005a4de0(int t) { return P(t,0x134); }


#pragma code_seg(".text$005A5130")
u32 __fastcall FUN_005a5130(u32 t, int dummy, unsigned char f)
{
	FUN_005a4e20();
	if (f & 1) FUN_005e5620(t);
	return t;
}


#pragma code_seg(".text$005A6140")
void __fastcall FUN_005a6140(int t)
{
	u32 *m;
	while (P(t,8) != 0) {
		m = (u32*)P(t,8);
		P(t,8) = *m;
		free(m);
	}
}


#pragma code_seg(".text$005A6170")
void __fastcall FUN_005a6170(u32 *t, int dummy, u32 p2)
{
	if (p2 < 4) p2 = 4;
	*t = p2;
	if (p2 < 0x200) { t[1] = p2 << 7; return; }
	if (p2 < 0x800) { t[1] = p2 << 5; return; }
	t[1] = p2 << 4;
}


#pragma code_seg(".text$005A61B0")
void __fastcall FUN_005a61b0(u32 *t)
{
	u32 *p3 = (u32*)malloc(t[1] + 8);
	u32 u2, *p1, *p4;
	*p3 = t[2];
	u2 = *t;
	p1 = p3 + 1;
	t[2] = (u32)p3;
	p4 = (u32*)((t[1] / u2 - 1) * u2 + (int)p1);
	for (p3 = p1; p3 < p4; p3 = (u32*)((int)p3 + u2)) {
		*p3 = u2 + (int)p3;
		u2 = *t;
	}
	*p4 = 0;
	t[3] = (u32)p1;
}


#pragma code_seg(".text$005A6290")
void __fastcall FUN_005a6290(int t)
{
	if (P(t,0xc) == 0) FUN_005a61b0();
	P(t,0xc) = *(u32*)P(t,0xc);
}

#pragma code_seg()
