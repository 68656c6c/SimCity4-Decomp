#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Ent { virtual int v0();
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44();
    virtual void v48(int, float); };
struct Sched {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual char v70(int); virtual void v74(int); };
struct Sub {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70();
    virtual void v74(int); virtual void vfn_0x78(); virtual void v7C(int); };
struct Tween { float FUN_004fa960(); };
extern Sched* DAT_00b43dd0;
struct cSC4Automaton {
  V64 V4 V1 V1 virtual void v118(int);
  char SetFlag(unsigned char on);
  char unknown_0x04[0x2f]; unsigned char field_0x33; char unknown_0x34[0xdc]; Ent **field_0x110; Ent **field_0x114;
};
#pragma code_seg(".text$00507F70")
char cSC4Automaton::SetFlag(unsigned char on)
{
  char r = 0;
  unsigned char flags = field_0x33;
  unsigned char cur = (flags >> 1) & 1;
  if (cur != on) {
    if (DAT_00b43dd0 != 0) {
      if (cur != 0) {
        Ent** it;
        for (it = field_0x110; it != field_0x114; it++) {
          if (*it != 0) {
            Sched* g = DAT_00b43dd0;
            g->v74((*it)->v0());
          }
        }
        ((Sub*)((char*)this + 4))->v7C(2);
        r = 1;
      } else {
        if ((flags & 1) == 0)
          v118(1);
        if ((field_0x33 & 1) != 0) {
          float t = ((Tween*)((char*)this + 0x1b0))->FUN_004fa960();
          bool ok = true;
          Ent** it;
          for (it = field_0x110; it != field_0x114; it++) {
            if (!ok)
              break;
            Ent* x = *it;
            if (x != 0) {
              if (t < 1.0f)
                x->v48(1, t);
              else
                x->v48(0, 1.0f);
              Sched* g = DAT_00b43dd0;
              ok = g->v70(x->v0()) != 0;
            }
          }
          if (ok)
            ((Sub*)((char*)this + 4))->v74(2);
        }
      }
    }
  } else {
    r = 1;
  }
  return r;
}
#pragma code_seg()


