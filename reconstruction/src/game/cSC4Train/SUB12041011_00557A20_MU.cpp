//@@block 00557A20
typedef unsigned int uint; typedef unsigned char uchar;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
#define FLD_00557A20(T,o) (*(T*)((char*)this+(o)))
struct Sub_00557A20 { V4 V1 virtual char IsX(); V16 virtual char Has(uint); };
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
        float r = FLD_00557A20(float, 0x80) = (float)DAT_00b21d78_00557A20.FUN_00913a46((float)DAT_00b21d0c_00557A20 * 0.0002777778f, (float)DAT_00b21d10_00557A20 * 0.0002777778f);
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
            FLD_00557A20(int, 0x2cc) = 0x4203;
        }
        else
        {
            if (s->Has(0x4215))
            {
                FLD_00557A20(int, 0x2cc) = 0x4201;
            }
            else
            {
                if (s->Has(0x4217))
                {
                    FLD_00557A20(int, 0x2cc) = 0x4208;
                }
                else
                {
                    if (s->Has(0x422c))
                    {
                        FLD_00557A20(int, 0x2cc) = 0x422d;
                    }
                    else
                    {
                        if (s->Has(0x422e))
                        {
                            FLD_00557A20(int, 0x2cc) = 0x422f;
                        }
                    }
                }
            }
        }
        int t = FLD_00557A20(int, 0x2cc);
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
        FLD_00557A20(int, 0x2f4) = 0;
        FLD_00557A20(char, 0x2f8) = 0;
    }
    return ok;
}
#pragma code_seg()


// submitted: wave27-a; model claude-opus-5-5
