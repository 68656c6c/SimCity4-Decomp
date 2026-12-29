//@@block 007E6500
#define D4(n) virtual void n##a(); virtual void n##b(); virtual void n##c(); virtual void n##d();
struct G204_O_007E6500 {
    virtual void a0();
    virtual void AddRef();
    virtual void Release();
    virtual void a3();
    virtual void a4();
    virtual void M14(unsigned v);
    virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11();
    virtual void M30(int *o);
    virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16();
    virtual void M44(int *o);
};
struct G204_L_007E6500 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void M0c(G204_O_007E6500 *o); };
struct G204_M_007E6500 { G204_O_007E6500 *Ctor_009134D6(); };
void *__cdecl G204_New_009133DA(unsigned n);
extern G204_L_007E6500 *DAT_00b43ccc;
struct G204_B_007E6500 {
    char pad_0xad[0x324]; int lvl;
    void SetCurrentViewLevelInfo(int *p);
};
#pragma code_seg(".text$007E6500")
void G204_B_007E6500::SetCurrentViewLevelInfo(int *p)
{
    int nw;
    int cur = lvl;
    int v = *p;
    if (cur != v)
    {
        lvl = v;
        *(int *)&p = cur;
        nw = v;
        G204_L_007E6500 *ms = DAT_00b43ccc;
        {
            void *m = G204_New_009133DA(0x2c);
            G204_O_007E6500 *o = m ? ((G204_M_007E6500 *)m)->Ctor_009134D6() : 0;
            o->AddRef();
            o->M14(0xc6cdbf1a);
            o->M30((int *)&p);
            o->M44(&nw);
            ms->M0c(o);
            o->Release();
        }
        {
            void *m = G204_New_009133DA(0x2c);
            G204_O_007E6500 *o = m ? ((G204_M_007E6500 *)m)->Ctor_009134D6() : 0;
            o->AddRef();
            o->M14(0xc6cdbf1b);
            o->M30((int *)&p);
            o->M44(&nw);
            ms->M0c(o);
            o->Release();
        }
    }
}
#pragma code_seg()




