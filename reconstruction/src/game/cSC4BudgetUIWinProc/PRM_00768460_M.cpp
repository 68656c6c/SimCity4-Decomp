#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Pn { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void Set(int, int); };
struct Win {
    virtual char QI(unsigned, void*);
    V1 virtual void Release();
    V16 V4 virtual void S23();
    V16 V16 V4 V4 V4 virtual void S68(int, int);
    virtual void S69();
};
struct Sub {
    virtual void vfn_0x00(); virtual void AddRef();
    virtual void Release();
    Sub* FUN_007862b0();
    char CreateSubBudgetWindow(Win**, int, int, int);
    char FUN_0077a1a0();
};
struct Mgr { V16 V16 V4 V1 virtual void S37(int); V1 V1 V1 virtual void S41(Win*); };
struct G3 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual int S3(); };
struct G4 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void S6(Win*); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void S10(Win*, int); };
extern G4* DAT_00b43ce0;
extern G3* DAT_00b43dc4;
Mgr* FUN_00913c46();
struct cSC4BudgetUIWinProc {
    char pad_u1[0x18];
    Sub* sub;
    char pad_0x1c[0x17c];
    int f198;
    void FUN_00767990();
    void DoSubBudgetWindow(int arg);
};
#pragma code_seg(".text$00768460")
void cSC4BudgetUIWinProc::DoSubBudgetWindow(int arg)
{
    Win* win = 0;
    if (sub == 0)
    {
        void* m = operator new(0x140);
        Sub* s;
        if (m != 0)
        {
            s = ((Sub*)m)->FUN_007862b0();
        }
        else
        {
            s = 0;
        }
        Sub* old = sub;
        if (s != old)
        {
            if (s != 0)
            {
                s->AddRef();
            }
            sub = s;
            if (old != 0)
            {
                old->Release();
            }
        }
        Sub* c_192 = sub;
        if (c_192->CreateSubBudgetWindow(&win, arg, f198, 0))
        {
            win->S69();
            win->S68(0x800, 1);
            win->S23();
            win->S68(0x800, 0);
            win->S68(0x100, 1);
            Pn* p = 0;
            if (win->QI(0x5386d516, &p))
            {
                p->Set(0x1000, 1);
                p->Set(0x2000, 1);
                p->Set(0x4000, 1);
            }
            DAT_00b43ce0->S10(win, 1);
            FUN_00913c46()->S41(win);
            G3* g = DAT_00b43dc4;
            FUN_00913c46()->S37(g->S3());
            DAT_00b43ce0->S6(win);
            win->Release();
            if (p != 0)
            {
                p->Release();
            }
        }
        sub->FUN_0077a1a0();
        Sub* c = sub;
        if (c != 0)
        {
            sub = 0;
            c->Release();
        }
        FUN_00767990();
    }
}
#pragma code_seg()
