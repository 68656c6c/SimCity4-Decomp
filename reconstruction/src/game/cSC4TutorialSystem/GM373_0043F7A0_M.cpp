#include "SC4MessageIDs.h"
struct Sv373a_0043F7A0 { virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void Reg(void *l, unsigned id); };
struct Sv373b_0043F7A0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void Set(unsigned id, void *v); virtual void s4(); virtual void Reg(void *l, unsigned id); };
struct Cf373_0043F7A0 {
    virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void z(); virtual char Query(); };
struct Rs373_0043F7A0 { void *vt; char *p; char pad_0x08[12]; void *Mk(void *src); };
extern Sv373a_0043F7A0 *DAT_00b43ccc;
extern Sv373b_0043F7A0 *DAT_00b43cac;
extern Cf373_0043F7A0 *DAT_00b43c94;
extern void *DAT_00b07e6c;
extern char VT_00a80810;
void __cdecl RZFree373(void *p);
class cSC4TutorialSystem_0043F7A0
{
public:
  char Init();

  char unknown_0x00[0x4];
  int unknown_0x04;
  int unknown_0x08;
};

#pragma code_seg(".text$0043F7A0")
char cSC4TutorialSystem_0043F7A0::Init()
{
    Sv373a_0043F7A0 *s = DAT_00b43ccc;
    if (s) {
        s->Reg(this ? &unknown_0x04 : 0, kSC4MessageTutorial_EndTutorial);
        s->Reg(this ? &unknown_0x04 : 0, kSC4MessagePostCityInitComplete);
        s->Reg(this ? &unknown_0x04 : 0, kSC4MessagePreSave);
    }
    Sv373b_0043F7A0 *u = DAT_00b43cac;
    if (u) {
        if (DAT_00b43c94->Query()) {
            u->Reg(this ? &unknown_0x08 : 0, 0);
            Rs373_0043F7A0 r;
            u->Set(0x6a382baf, r.Mk(DAT_00b07e6c));
            r.vt = &VT_00a80810;
            if (r.p) RZFree373(r.p);
        }
    }
    return 1;
}
#pragma code_seg()
