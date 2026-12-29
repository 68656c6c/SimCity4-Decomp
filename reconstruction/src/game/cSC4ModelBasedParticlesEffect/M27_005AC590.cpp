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
extern u32 DAT_00b22d4c;
void FUN_005e5620(u32);
void FUN_005ac5b0();
void FUN_005b9df0();

void __fastcall FUN_005ac5b0(int t);

#pragma code_seg(".text$005AC590")
u32 __fastcall FUN_005ac590(u32 t, int dummy, unsigned char f)
{
	FUN_005ac5b0();
	if (f & 1) FUN_005e5620(t);
	return t;
}


#pragma code_seg(".text$005ADCB0")
int __fastcall FUN_005adcb0(int t)
{
	FUN_005b9df0();
	P(t,0x1c) = DAT_00b22d4c; P(t,0x20) = DAT_00b22d4c; P(t,0x24) = DAT_00b22d4c;
	P(t,0x38) = DAT_00b22d4c; P(t,0x3c) = DAT_00b22d4c; P(t,0x40) = DAT_00b22d4c;
	P(t,0x44) = 0;
	return t;
}

#pragma code_seg()
