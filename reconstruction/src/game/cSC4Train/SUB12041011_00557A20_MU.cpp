typedef unsigned int uint; typedef unsigned char uchar;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Sub_00557A20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char IsX();
    virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual char Has(uint); };
struct Tween_00557A20 { float cur; float tgt; int a; int b; float FUN_004fa960(); };
struct Rand_00557A20 { double FUN_00913a46(double lo, double hi); uint FUN_00913a06(uint n); };
extern Rand_00557A20 DAT_00b21d78_00557A20;
extern uint DAT_00b21d0c_00557A20; extern uint DAT_00b21d10_00557A20;
extern uchar DAT_00b21d06_00557A20; extern uchar DAT_00b21d07_00557A20; extern uchar DAT_00b21d08_00557A20; extern uchar DAT_00b21d09_00557A20;
struct Train_00557A20 {
  V16 V4 V4 V4 V1 V1 virtual void SetFlag(uint, int);
  V64 V64 V16 V16 V4 virtual void SetX_00557A20(int);
  char Init_00556F80_00557A20();
  char Init();
  char unknown_0x04[0x7c]; float field_0x80; char unknown_0x84[0x248]; int field_0x2cc; char unknown_0x2d0[0x24]; int field_0x2f4;
  char field_0x2f8;
};
#pragma code_seg(".text$00557A20")
char Train_00557A20::Init()
{
    Sub_00557A20* s = (Sub_00557A20*)((char*)this + 4);
    char ok = 1;
    if (!s->IsX())
    {
        ok = Init_00556F80_00557A20();
        SetFlag(0x10000000, 0);
        float r = field_0x80 = (float)DAT_00b21d78_00557A20.FUN_00913a46((float)DAT_00b21d0c_00557A20 * 0.0002777778f, (float)DAT_00b21d10_00557A20 * 0.0002777778f);
        Tween_00557A20* tw = (Tween_00557A20*)((char*)this + 0x1a0);
        if (r != tw->tgt)
        {
            tw->cur = tw->FUN_004fa960();
            tw->tgt = r;
            tw->a = 0;
            tw->b = 0;
        }
        if (s->Has(0x4216))
        {
            field_0x2cc = 0x4203;
        }
        else
        {
            if (s->Has(0x4215))
            {
                field_0x2cc = 0x4201;
            }
            else
            {
                if (s->Has(0x4217))
                {
                    field_0x2cc = 0x4208;
                }
                else
                {
                    if (s->Has(0x422c))
                    {
                        field_0x2cc = 0x422d;
                    }
                    else
                    {
                        if (s->Has(0x422e))
                        {
                            field_0x2cc = 0x422f;
                        }
                    }
                }
            }
        }
        int t = field_0x2cc;
        if (t)
        {
            int v;
            if (t == 0x4203)
            {
                v = DAT_00b21d06_00557A20 + DAT_00b21d78_00557A20.FUN_00913a06(DAT_00b21d07_00557A20 - DAT_00b21d06_00557A20);
            }
            else
            {
                v = DAT_00b21d08_00557A20 + DAT_00b21d78_00557A20.FUN_00913a06(DAT_00b21d09_00557A20 - DAT_00b21d08_00557A20);
            }
            SetX_00557A20(v);
        }
        field_0x2f4 = 0;
        field_0x2f8 = 0;
    }
    return ok;
}
#pragma code_seg()
