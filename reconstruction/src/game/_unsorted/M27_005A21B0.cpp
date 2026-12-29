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
extern "C" { void FUN_0090cf63(void*); }
int __fastcall FUN_005a23d0(int,int,unsigned char);
void FUN_005e5620(int);

#pragma code_seg(".text$005A21B0")
void __fastcall FUN_005a21b0(int t)
{
	if (P(t,8) != 0) FUN_0090cf63((void*)P(t,8));
}


#pragma code_seg(".text$005A23D0")
int __fastcall FUN_005a23d0(int t, int dummy, unsigned char f)
{
	if (P(t,8) != 0) FUN_0090cf63((void*)P(t,8));
	if (f & 1) FUN_005e5620(t);
	return t;
}

#pragma code_seg()
