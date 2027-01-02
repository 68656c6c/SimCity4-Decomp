#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct BCtl {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void Flag(int, int);
};
struct BWin {
    virtual char Query(unsigned int, BCtl**); V1 virtual void Release();
    V16 V4 virtual void Run();
    V16 V16 V4 V4 V4 virtual void Flag(int, int); virtual void Center();
};
struct BApp { V16 V16 V4 V4 V1 virtual void Add(BWin*); };
BApp* FUN_00913c46();
struct BSub {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    BSub* FUN_007862b0();
    char CreateSubBudgetWindow(BWin**, int, int, int);
    char FUN_0077a1a0();
};
struct BBudget {
    char unknown_0x00[0x1c]; BSub* sub; char unknown_0x20[8]; int f28;
    void DoIndividualBudgetWindow(int);
};
#pragma code_seg(".text$00786530")
void BBudget::DoIndividualBudgetWindow(int arg)
{
    BWin* win = 0;
    if (!sub)
    {
        void* m = operator new(0x140);
        BSub* s;
        if (m)
        {
            s = ((BSub*)m)->FUN_007862b0();
        }
        else
        {
            s = 0;
        }
        BSub* old = sub;
        if (s != old)
        {
            if (s)
            {
                s->AddRef();
            }
            sub = s;
            if (old)
            {
                old->Release();
            }
        }
        BSub* c_191 = sub;
        if (c_191->CreateSubBudgetWindow(&win, 0, f28, arg))
        {
            BWin* w = *(BWin* volatile*)&win;
            BCtl* ctl;
            w->Center();
            w->Flag(0x800, 1);
            w->Run();
            w->Flag(0x800, 0);
            w->Flag(0x100, 1);
            ctl = 0;
            if (w->Query(0x5386d516, &ctl))
            {
                ctl->Flag(0x1000, 1);
                ctl->Flag(0x2000, 1);
                ctl->Flag(0x4000, 1);
            }
            FUN_00913c46()->Add(w);
            w->Release();
            if (ctl)
            {
                ctl->Release();
            }
        }
        sub->FUN_0077a1a0();
        BSub* t = sub;
        if (t)
        {
            sub = 0;
            t->Release();
        }
    }
}
#pragma code_seg()
