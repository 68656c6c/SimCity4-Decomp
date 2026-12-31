struct X881 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Is(unsigned); };
struct O881 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual X881* Get(); };
struct Msg881 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual int Data(); virtual O881* Obj();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual int Val(); };
struct B1_881 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void s13(O881*); virtual void s14(O881*); virtual void s15(int); virtual void s16(int, bool); virtual void s17(int); };
struct B2_881 { virtual bool DoDispatchBegin(Msg881* m); };
struct D881 : B1_881, B2_881 { int pad[3]; int m14; virtual bool DoDispatchBegin(Msg881* m); };
#pragma code_seg(".text$006AC5C0")
bool D881::DoDispatchBegin(Msg881* m) {
  switch (m->Type()) {
  case 0x99ef1143: {
    O881* o = m->Obj();
    if (!o->Get()->Is(0x29244db)) s14(o);
    return true;
  }
  case 0x99ef1142: {
    O881* o = m->Obj();
    if (!o->Get()->Is(0x29244db)) s13(o);
    return true;
  }
  case 0x894671f6:
    if (m->Data() == m14) s17(m->Val());
    return true;
  case 0xe94671eb:
    if (m->Data() == m14) s15(m->Val());
    return true;
  case 0xe94671ed:
    if (m->Data() == m14) s16(m->Val(), false);
    return true;
  case 0xe94671ec:
    if (m->Data() == m14) s16(m->Val(), true);
    return true;
  }
  return false;
}
#pragma code_seg()



