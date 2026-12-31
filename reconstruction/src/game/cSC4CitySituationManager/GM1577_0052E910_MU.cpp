#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned int uint;
struct Rc_0052E910 { virtual void vfn_0x00(); virtual void AddRef(); virtual void Release(); };
struct Key { uint a; uint b; uint c; };
struct Dlg_0052E910 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual Rc_0052E910* s3();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void s7(void*); };
struct Pause_0052E910 { void FUN_005f9320(int, int, int, int); void FUN_005f9360(); };
struct AEMS_0052E910 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void s6(int); };
struct PS_0052E910 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void* s6(); virtual uint s7(); };
struct Sit_0052E910 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual PS_0052E910* s5(); };
struct WM_0052E910 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void s6(Rc_0052E910*); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void s10(Rc_0052E910*, int); };
struct Main_0052E910 { V16 V16 V4 V1 virtual void s37(void*); V1 V1 V1 virtual void s41(Rc_0052E910*); };
struct Obj_0052E910 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void* s7(); };
struct Res_0052E910 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Get(Key*, uint, Obj_0052E910**, int, int); };
struct Snd_0052E910 { V16 V16 V16 V4 V4 virtual void s56(int); };
extern WM_0052E910* DAT_00b43ce0_0052E910;
extern Res_0052E910* DAT_00b43ca8_0052E910;
extern Snd_0052E910* DAT_00b43dc4_0052E910;
extern void* DAT_00b43dc8_0052E910;
char FUN_005f9480_0052E910(Key*, int, uint, uint, Dlg_0052E910**);
AEMS_0052E910* FUN_00602640_0052E910();
char FUN_005fd480_0052E910(void*, uint, void*);
Main_0052E910* FUN_00913c46_0052E910();
struct View_0052E910 { void FUN_0046d3a0(int, int); };
struct CSM_0052E910 {
    char pad_u1[0x10]; char f10[0xa28 - 0x10]; Rc_0052E910* cur; View_0052E910* view; char pad_0xa30[0xa48 - 0xa30]; int mode;
    void FUN_0052cc50_0052E910(Rc_0052E910*, void*, Sit_0052E910*);
    void ShowSituationPopup(void* a, Sit_0052E910* b);
};
#pragma code_seg(".text$0052E910")
void CSM_0052E910::ShowSituationPopup(void* a, Sit_0052E910* b)
{
    Dlg_0052E910* dlg;
    Key key;
    Pause_0052E910 pause;
    uint id;
    if (view)
    {
        view->FUN_0046d3a0(4, 0);
    }
    if (a == 0)
    {
        mode = 5;
    }
    dlg = 0;
    key.a = 0;
    key.b = 0x96a006b0;
    switch (mode)
    {
        default:
        key.c = 0x2bb16d50;
        id = 0xebb16d71;
        break;
        case 2:
        key.c = 0x4bbc080f;
        id = 0xebbc081e;
        break;
        case 1:
        case 5:
        key.c = 0xbbc06b6;
        id = 0xebbc081e;
        break;
    }
    if (FUN_005f9480_0052E910(&key, 0, id, 0x5386d516, &dlg))
    {
        FUN_00602640_0052E910()->s6(0);
        pause.FUN_005f9320(0, 1, 1, 1);
        dlg->s7(f10);
        FUN_0052cc50_0052E910(dlg->s3(), a, b);
        Rc_0052E910* d = dlg->s3();
        Rc_0052E910* o = cur;
        if (d != o)
        {
            if (d)
            {
                d->AddRef();
            }
            cur = d;
            if (o)
            {
                o->Release();
            }
        }
        if (b)
        {
            uint v;
            if (!FUN_005fd480_0052E910(b->s5()->s6(), 0x2be8fbf3, &v))
            {
                v = b->s5()->s7() == 0x480e6151 ? 0x6be8846c : 0x0be8824f;
            }
            Obj_0052E910* obj;
            Key k2;
            k2.a = 0x6534284a;
            k2.b = 0x690f693f;
            k2.c = v;
            obj = 0;
            if (DAT_00b43ca8_0052E910->Get(&k2, 0xa52160f5, &obj, 0, 0))
            {
                int snd;
                if (FUN_005fd480_0052E910(obj->s7(), 0xec1b2361, &snd))
                {
                    DAT_00b43dc4_0052E910->s56(snd);
                }
            }
            if (obj)
            {
                obj->Release();
            }
        }
        WM_0052E910* c_7 = DAT_00b43ce0_0052E910;
        c_7->s10(dlg->s3(), 1);
        {
            Dlg_0052E910* d2 = dlg;
            Main_0052E910* bm = FUN_00913c46_0052E910();
            bm->s41(d2->s3());
        }
        { WM_0052E910* c2 = DAT_00b43ce0_0052E910; c2->s6(dlg->s3()); }
        FUN_00913c46_0052E910()->s37(DAT_00b43dc8_0052E910);
        pause.FUN_005f9360();
    }
    if (dlg)
    {
        dlg->Release();
    }
}
#pragma code_seg()


