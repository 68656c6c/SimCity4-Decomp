//@@block 005B0A50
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

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

struct S408420_5B0A50 { void Init(u32,u32,void*); };
#pragma code_seg(".text$005B0A50")
u32 * FUN_005b0a50(u32 *a, u32 *b, u32 *c)
{
	u32 *p1 = c;
	for (; a != b; a += 4) {
		if (p1 != 0) {
			p1[0] = 0; p1[1] = 0; p1[2] = 0;
			((S408420_5B0A50*)p1)->Init(a[0], a[1], &c);
			p1[3] = a[3];
		}
		p1 += 4;
	}
	return p1;
}
#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()




