#include "SC4MessageIDs.h"
typedef unsigned int uint;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Vec3 { int x, y, z; };
struct IR { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char f3(uint); };
struct LL { char Contains(void*); };
struct IO {
  virtual char QI(uint, void*); virtual void vfn_0x04(); virtual void Release(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual IR* f6(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual LL* f9();
};
struct IMsg {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual uint f4(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual int f9(); virtual IO* f10();
      virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
      virtual int f14(); virtual int f15();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual int f19();
      virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
      virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
      virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
      virtual int f32();
};
struct Self {
  V16 V16 V4 V4 V4 V1 virtual void f45(); V1 V1 virtual void f48(); V1
  virtual void f50(int, IO*); virtual void f51(int); V1 virtual void f53(IO*); virtual void f54(IO*);
  virtual void f55(IO*); virtual void f56(); virtual void f57(IO*); virtual void f58(); virtual void f59(IO*);
  V1 V1 V1 virtual void f63(int, int);
};
struct Cam { char pad_u1[0xc]; int mc; char p1[0x2c]; Vec3 p3c; };
extern Cam* DAT_00b43dd8;
extern float DAT_00a95518[];
extern char DAT_00b0996c;
extern "C" float __cdecl FUN_005d6f90(const Vec3*, const Vec3*);
struct ARW {
  IO* p;
  void* addr();
  __forceinline ARW() { p = 0; }
  __forceinline ~ARW() { if (p) p->Release(); }
};
struct cSC4AircraftManagerT {
  char pad_u2[0xa24]; Vec3 a24; unsigned char p1; char a31; char pad_u3[0xe]; char a40;
  bool DoMessage(IMsg* msg);
};
#define SELF ((Self*)((char*)this - 0xc))
#pragma code_seg(".text$00506970")
bool cSC4AircraftManagerT::DoMessage(IMsg* msg)
{
    switch (msg->f4())
    {
        case kSC4MessagePostCityInit:
        SELF->f56();
        return true;
        case kSC4MessagePreViewFilterChange:
        {
            IO* a = msg->f10();
            int a_74 = msg->f15();
            SELF->f50(a_74, a);
            return true;
        }
        case kSC4MessagePreCityShutdown:
        SELF->f45();
        return true;
        case kSC4MessageBuildingCompletionChange:
        {
            IO* p = msg->f10();
            if (p->f9()->Contains(&DAT_00b0996c))
            {
                SELF->f53(p);
                return true;
            }
            break;
        }
        case kSC4MessageSimEmergencyPauseChange:
        a31 = msg->f9() != 0;
        return true;
        case kSC4MessageInsertOccupant:
        {
            IO* p = msg->f10();
            if (!p->f6()->f3(0x29244db))
            {
                SELF->f54(p);
                return true;
            }
            break;
        }
        case kSC4MessageNetworkOccupantUsableChange:
        {
            int a = msg->f32();
            bool b = msg->f9() != 0;
            if (a != 0 && b)
            {
                SELF->f51(a);
                return true;
            }
            break;
        }
        case kSC4MessageAnimationTick:
        {
            int a = msg->f14();
            int a_3 = msg->f19();
            SELF->f63(a, a_3);
            return true;
        }
        case kSC4MessageRemoveOccupant:
        {
            IO* p = msg->f10();
            if (!p->f6()->f3(0x29244db))
            {
                SELF->f55(p);
                return true;
            }
            break;
        }
        case 0xc9f775bb:
        SELF->f58();
        return true;
        case kSC4MessageViewTChange3:
        if (a40 == 0)
        {
            Cam* c = DAT_00b43dd8;
            Vec3* cp = &c->p3c;
            Vec3* me = &a24;
            if (FUN_005d6f90(me, cp) > DAT_00a95518[c->mc])
            {
                *me = *cp;
                SELF->f48();
                return true;
            }
        }
        break;
        case kSC4MessageViewZRChange3:
        SELF->f48();
        return true;
        case kSC4MessageMouseScrollBegin:
        a40 = 1;
        break;
        case kSC4MessageOccupantGroupChanged:
        {
            IO* p = msg->f10();
            ARW ar;
            if (p == 0)
            {
                break;
            }
            if (p->QI(0xa9b40f05, ar.addr()))
            {
                SELF->f59(ar.p);
            }
            break;
        }
        case kSC4MessageMouseScrollEnd:
        a40 = 0;
        SELF->f48();
        return true;
        case kSC4MessageRemoveAutomataController:
        IO* a_61 = msg->f10();
        SELF->f57(a_61);
        break;
    }
    return true;
}
#pragma code_seg()





