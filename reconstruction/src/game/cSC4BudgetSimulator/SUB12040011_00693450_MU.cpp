#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct StrB_00693450 { char* p; char* e; char* c; const char* c_str() const { return p; } };
struct __declspec(novtable) StrI_00693450 { virtual void q(); };
struct Str_00693450 : StrI_00693450, StrB_00693450 { };
__forceinline const char* CStr_00693450(const StrB_00693450& b) { return b.p; }
struct Cz_00693450 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual char* Text(); };
struct Msg_00693450 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual unsigned d9();
    virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void vfn_0x38();
    virtual Cz_00693450* d15(); };
struct Sim_00693450 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10();
  virtual void Set(__int64); virtual __int64 Get(); virtual void f1c(int, int);
      virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
      virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
      virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
      virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
      virtual void f60();
  void FUN_00690450(); void FUN_00690490(); void FUN_0068fe10(); void FUN_00692510(); void FUN_006900f0();
};
struct CmdV_00693450 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual Str_00693450& arg(int); };
struct Cmd_00693450 { void* vt; char unknown_0x04[0x38]; Cmd_00693450(char*); int FUN_00913e8a(); ~Cmd_00693450(); };
__int64 FUN_0090fc6f_00693450(const char*);
struct City_00693450 { V16 V4 V1 V1 virtual char f58(); V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V1 V16 V4 V4 virtual float f164(); virtual float f168(); };
extern City_00693450* DAT_00b43cec_00693450;
struct Rand_00693450 { double U(); };
extern Rand_00693450 DAT_00b47b78_00693450;
struct Dis_00693450 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual int f18(int, int); };
struct Dm_00693450 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual Dis_00693450* f1c(unsigned); };
extern Dm_00693450* DAT_00b43d3c_00693450;
extern float DAT_00a94d54_00693450;
struct BS_00693450 { char pad_0x0[0x4c]; int f_0x4c; char pad_0x50[0x7fc]; char f_0x84c;  char DoMessage(Msg_00693450* m); };
#pragma code_seg(".text$00693450")
char BS_00693450::DoMessage(Msg_00693450* m)
{
    switch (m->type())
    {
        case kSC4MessageToggleBudgetDialog:
        switch (m->d9())
        {
            case 0xc92230ee:
            f_0x84c = 0;
            ((Sim_00693450*)((char*)this - 4))->f60();
            return 1;
            case 0x892230f2:
            f_0x84c = 1;
            ((Sim_00693450*)((char*)this - 4))->f60();
            return 1;
        }
        break;
        case kSC4MessageCityEstablished:
        {
            Sim_00693450* s = (Sim_00693450*)((char*)this - 4);
            s->FUN_00690450();
            s->FUN_00690490();
        }
        return 1;
        case 0x230e27ac:
        {
            switch (m->d9())
            {
                case 0xcbf31943:
                if (DAT_00b43cec_00693450->f58())
                {
                    ((Sim_00693450*)((char*)this - 4))->f1c(10000, 0);
                    ++f_0x4c;
                    if (DAT_00b47b78_00693450.U() < 1.0f - 1.0f / ((float)f_0x4c * 0.2f + 1.0f))
                    {
                        Dis_00693450* d = DAT_00b43d3c_00693450->f1c(0x42963812);
                        if (d)
                        {
                            float w = DAT_00b43cec_00693450->f164();
                            float h = DAT_00b43cec_00693450->f168();
                            float x = (float)(DAT_00b47b78_00693450.U() * w * 0.25 + 3.0f * (w * 0.125f));
                            float y = (float)(DAT_00b47b78_00693450.U() * h * 0.25 + 3.0f * (h * 0.125f));
                            if (d->f18((int)x, (int)y))
                            {
                                f_0x4c = 0;
                            }
                        }
                    }
                }
                return 1;
                case 0x4ab87766:
                {
                    Sim_00693450* s = (Sim_00693450*)((char*)this - 4);
                    s->Set(s->Get() + 1000);
                }
                return 1;
                case 0x493f4fe6:
                {
                    Cmd_00693450 c(m->d15()->Text());
                    if (c.FUN_00913e8a() >= 2)
                    {
                        __int64 a_87 = FUN_0090fc6f_00693450(((CmdV_00693450*)&c)->arg(1).c_str());
                        ((Sim_00693450*)((char*)this - 4))->Set(a_87);
                        return 1;
                    }
                }
                break;
            }
            return 0;
        }
        case 0x66956810:
        ((Sim_00693450*)((char*)this - 4))->FUN_0068fe10();
        return 1;
        case kSC4MessageSimNewMonth:
        ((Sim_00693450*)((char*)this - 4))->FUN_00692510();
        return 1;
        case kSC4MessageSimNewDay:
        ((Sim_00693450*)((char*)this - 4))->FUN_006900f0();
        return 1;
    }
    return 1;
}
