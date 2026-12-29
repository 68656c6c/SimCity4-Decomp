//@@block 00525550
struct X_00525550_00525550_00525550 { char pad_0xad[4]; };
struct Y_00525550_00525550_00525550 { virtual void a0_00525550_00525550(); virtual void a1_00525550_00525550(); virtual void a2(); virtual void a3_00525550_00525550(); virtual void a4_00525550_00525550(); virtual void a5_00525550_00525550(); virtual void a6_00525550_00525550(); virtual void a7_00525550_00525550(); virtual void a8(); virtual void a9_00525550_00525550();
    virtual void Get(char *out); };
struct P_00525550_00525550_00525550 { virtual void a0_00525550_00525550(); virtual void a1_00525550_00525550(); virtual void a2(); virtual void a3_00525550_00525550(); virtual void a4_00525550_00525550();
    virtual Y_00525550_00525550_00525550 *At(int i); };
struct S_00525550_00525550_00525550 { virtual void v0_00525550_00525550(); virtual void AddRef(); virtual void Release(); virtual void v3(); virtual void v4();
    virtual void Set5(unsigned v); virtual void v6_00525550_00525550(); virtual void v7_00525550_00525550(); virtual void v8_00525550_00525550(); virtual void v9_00525550_00525550(); virtual void v10_00525550_00525550();
    virtual void Set11(int v); virtual void v12_00525550_00525550(); virtual void v13_00525550_00525550(); virtual void v14_00525550_00525550(); virtual void v15_00525550_00525550();
    virtual void Set16(int v); virtual void v17_00525550_00525550(); virtual void v18_00525550_00525550(); virtual void v19_00525550_00525550(); virtual void v20_00525550_00525550();
    virtual void Set21(int v); };
struct W_00525550_00525550_00525550 { S_00525550_00525550_00525550 *Ctor_009134d6(); };
struct G_00525550_00525550_00525550 { virtual void v0_00525550_00525550(); virtual void v1_00525550_00525550(); virtual void v2_00525550_00525550(); virtual void v3();
    virtual void Reg(S_00525550_00525550_00525550 *s, int z); };
struct R_00525550_00525550_00525550 { char b[0x14]; void *Ctor_00915E8E(unsigned p); void Dtor_00915EB5(); };
struct O_00525550_00525550_00525550 { virtual void a0_00525550_00525550(); virtual void a1_00525550_00525550(); virtual void a2(); virtual void a3_00525550_00525550(); virtual void a4_00525550_00525550(); virtual void a5_00525550_00525550(); virtual void a6_00525550_00525550();
    virtual void Set7(int a, void *b);
    virtual int F8(int a);
    virtual void c0_00525550_00525550(); virtual void c1_00525550_00525550(); virtual void c2_00525550_00525550(); virtual void c3_00525550_00525550(); virtual void c4_00525550_00525550(); virtual void c5_00525550_00525550(); virtual void c6_00525550_00525550(); virtual void c7_00525550_00525550(); virtual void c8_00525550_00525550();
    virtual X_00525550_00525550_00525550 *F18(int a); };
int __cdecl FUN_0051d120_00525550_00525550(Y_00525550_00525550_00525550 *y);
void *__cdecl FUN_009133da_00525550_00525550(unsigned n);
#pragma code_seg(".text$00525550")
bool __cdecl sActivateSituation_00525550(int a, P_00525550_00525550_00525550 *p, O_00525550_00525550_00525550 *o2, O_00525550_00525550_00525550 *o)
{
    X_00525550_00525550_00525550 *x = o->F18(o->F8(a));
    int r; char flag;
    *(char *)&r = 0;
    int n = FUN_0051d120_00525550_00525550(p->At(0));
    p->At(1)->Get(&flag);
    if (x && n) {
        W_00525550_00525550_00525550 *w = (W_00525550_00525550_00525550 *)FUN_009133da_00525550_00525550(0x2c);
        S_00525550_00525550_00525550 *s = w ? w->Ctor_009134d6() : 0;
        s->AddRef();
        s->Set5(0xac1045ef);
        s->Set11(n);
        s->Set16((unsigned char)flag);
        s->Set21(0);
        (*(G_00525550_00525550_00525550 **)0xb43ccc)->Reg(s, 0);
        s->Release();
        *(char *)&r = 1;
    }
    R_00525550_00525550_00525550 l;
    o2->Set7(1, l.Ctor_00915E8E(r));
    l.Dtor_00915EB5();
    return true;
}
#pragma code_seg()








