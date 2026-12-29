//@@block 005AB2F0
typedef unsigned int u32_005AB2F0;
#define P(p,o) (*(u32_005AB2F0*)((char*)(p)+(o)))
#define VT(o,off) ((*(void***)(o))[(off)/4])
#define V0(o,off) ((int(__fastcall*)(void*,int))VT(o,off))((void*)(o),0)
#define V1(o,off,a) ((int(__stdcall*)(void*,int,int))VT(o,off))((void*)(o),0,(int)(a))
#define V2(o,off,a,b) ((int(__fastcall*)(void*,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b))
#define V3(o,off,a,b,c) ((int(__fastcall*)(void*,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c))
#define V4(o,off,a,b,c,d) ((int(__fastcall*)(void*,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d))
#define V5(o,off,a,b,c,d,e) ((int(__fastcall*)(void*,int,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d),(int)(e))
#define V6(o,off,a,b,c,d,e,f) ((int(__fastcall*)(void*,int,int,int,int,int,int,int))VT(o,off))((void*)(o),0,(int)(a),(int)(b),(int)(c),(int)(d),(int)(e),(int)(f))
void FUN_005db4b0_005AB2F0(int*, int*);

struct S_005AB2F0_005AB2F0 { virtual void v0_005AB2F0(); virtual void v1_005AB2F0(); virtual void v2_005AB2F0(); virtual void v3(); virtual void v4(); virtual void v5_005AB2F0(); virtual void v6_005AB2F0(); virtual void R7(void *p); virtual void v8_005AB2F0(); virtual void v9_005AB2F0(); virtual void v10_005AB2F0(); virtual void v11_005AB2F0(); virtual void R12(void *p); };
#pragma code_seg(".text$005AB2F0")
void FUN_005ab2f0_005AB2F0(S_005AB2F0_005AB2F0 *s, int *t)
{
    {
        int v;
        s->R7(&v);
    }
    FUN_005db4b0_005AB2F0((int*)s, t);
    s->R12(t + 3);
    s->R12(t + 4);
    s->R12(t + 5);
    s->R12(t + 6);
}
#pragma code_seg()







