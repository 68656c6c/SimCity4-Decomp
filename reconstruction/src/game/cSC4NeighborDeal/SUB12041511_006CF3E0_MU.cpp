//@@block 006CF3E0
// rewrite gm1496: cSC4NeighborDeal::Clone_006CF3E0 (Mac name hint)
void *__cdecl FUN_005e55e0_006CF3E0(unsigned size);
struct CityRec6CF_006CF3E0 { int id; };
struct Region6CF_006CF3E0 {
  virtual void f0_006CF3E0(); virtual void f1(); virtual void f2(); virtual void f3_006CF3E0();
  virtual void f4_006CF3E0(); virtual void f5_006CF3E0(); virtual void f6_006CF3E0(); virtual void f7();
  virtual void f8_006CF3E0(); virtual void f9_006CF3E0(); virtual void f10();
  virtual CityRec6CF_006CF3E0 *GetCity(int x, int y);   // 0x2c
};
#define P1_006CF3E0(a) virtual void a();
#define P5_006CF3E0(a) P1_006CF3E0(a##0) P1_006CF3E0(a##1) P1_006CF3E0(a##2) P1_006CF3E0(a##3) P1_006CF3E0(a##4)
#define P10_006CF3E0(a) P5_006CF3E0(a##a) P5_006CF3E0(a##b)
struct Mgr6CF_006CF3E0 {
  P10_006CF3E0(f0_006CF3E0) P10_006CF3E0(f1) P10_006CF3E0(f2) P5_006CF3E0(f3_006CF3E0)
  virtual Region6CF_006CF3E0 *GetRegion();   // 0x8c
  virtual int GetCityID();          // 0x90
};
extern Mgr6CF_006CF3E0 *DAT_00b43c94_006CF3E0;
struct Deal6CF_006CF3E0 {
  virtual void f0_006CF3E0();
  virtual void AddRef();                     // 0x4
  virtual void Release();                    // 0x8
  virtual void SetFrom(int x, int y);        // 0xc
  virtual void f10();
  virtual void SetTo(int x, int y);          // 0x14
  virtual void f18_006CF3E0(); virtual void f1c_006CF3E0();
  virtual unsigned GetType();                // 0x20
  virtual void SetType(unsigned t);          // 0x24
  P10_006CF3E0(g0) P5_006CF3E0(g1) P1_006CF3E0(g2) P1_006CF3E0(g3) P1_006CF3E0(g4) P1_006CF3E0(g5) P1_006CF3E0(g6) P1_006CF3E0(g7) P1_006CF3E0(g8)       // 0x28..0x7c
  virtual void CopyFrom(Deal6CF_006CF3E0 *src);       // 0x80
  P1_006CF3E0(h0) P1_006CF3E0(h1) P1_006CF3E0(h2) P1_006CF3E0(h3)                 // 0x84..0x90
  virtual void SetFlag(int f, int on);       // 0x94
  Deal6CF_006CF3E0 *FUN_006cf270();
  bool Clone(Deal6CF_006CF3E0 **out, int flag);
  char pad_0x4[0x24 - 4];
  int fromX, fromY;    // +0x24
  int toX, toY;        // +0x2c
};

#pragma code_seg(".text$006CF3E0")
bool Deal6CF_006CF3E0::Clone(Deal6CF_006CF3E0 **out, int flag)
{
    void *mem = FUN_005e55e0_006CF3E0(0x80);
    Deal6CF_006CF3E0 *d = mem ? ((Deal6CF_006CF3E0 *)mem)->FUN_006cf270() : 0;
    if (d)
    {
        d->AddRef();
    }
    *out = d;
    d->AddRef();
    d->CopyFrom(this);
    d->SetFlag(0x80, flag);
    int cityID = DAT_00b43c94_006CF3E0->GetCityID();
    CityRec6CF_006CF3E0 *to = DAT_00b43c94_006CF3E0->GetRegion()->GetCity(toX, toY);
    CityRec6CF_006CF3E0 *from = DAT_00b43c94_006CF3E0->GetRegion()->GetCity(fromX, fromY);
    if (to && from)
    {
        if (cityID != to->id)
        {
            d->SetFrom(fromX, fromY);
            d->SetTo(toX, toY);
            switch (d->GetType())
            {
                case 0x4773ffe0: d->SetType(0x4773ffe1); break;
                case 0x4773ffe1: d->SetType(0x4773ffe0); break;
                case 0x4773ffe2: d->SetType(0x4773ffe3); break;
                case 0x4773ffe3: d->SetType(0x4773ffe2); break;
                case 0x4773ffe5: d->SetType(0x4773ffe4); break;
                case 0x4773ffe4: d->SetType(0x4773ffe5); break;
            }
        }
    }
    else
    {
        d->SetFlag(4, 1);
    }
    d->Release();
    return true;
}
#pragma code_seg()


// submitted: pilot1-b; model claude-opus-5-5
