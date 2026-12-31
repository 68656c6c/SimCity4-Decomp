// rewrite gm1496: cSC4NeighborDeal::Clone_006CF3E0 (Mac name hint)
struct CityRec6CF_006CF3E0 { int id; };
struct Region6CF_006CF3E0 {
  virtual void f0_006CF3E0(); virtual void f1(); virtual void f2(); virtual void f3_006CF3E0();
  virtual void f4_006CF3E0(); virtual void f5_006CF3E0(); virtual void f6_006CF3E0(); virtual void f7();
  virtual void f8_006CF3E0(); virtual void f9_006CF3E0(); virtual void f10();
  virtual CityRec6CF_006CF3E0 *GetCity(int x, int y);   // 0x2c
};
struct Mgr6CF_006CF3E0 {
  virtual void f0_006CF3E0f0_006CF3E00(); virtual void f0_006CF3E0f0_006CF3E01(); virtual void f0_006CF3E0f0_006CF3E02(); virtual void f0_006CF3E0f0_006CF3E03();
  virtual void f0_006CF3E0f0_006CF3E04(); virtual void f0_006CF3E0b0(); virtual void f0_006CF3E0b1(); virtual void f0_006CF3E0b2();
  virtual void f0_006CF3E0b3(); virtual void f0_006CF3E0b4(); virtual void f1f10(); virtual void f1f11();
  virtual void f1f12(); virtual void f1f13(); virtual void f1f14(); virtual void f1b0();
  virtual void f1b1(); virtual void f1b2(); virtual void f1b3(); virtual void f1b4();
  virtual void f2f20(); virtual void f2f21(); virtual void f2f22(); virtual void f2f23();
  virtual void f2f24(); virtual void f2b0(); virtual void f2b1(); virtual void f2b2();
  virtual void f2b3(); virtual void f2b4(); virtual void f3_006CF3E00(); virtual void f3_006CF3E01();
  virtual void f3_006CF3E02(); virtual void f3_006CF3E03(); virtual void f3_006CF3E04();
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
  virtual void g0g00(); virtual void g0g01(); virtual void g0g02(); virtual void g0g03();
  virtual void g0g04(); virtual void g0b0(); virtual void g0b1(); virtual void g0b2();
  virtual void g0b3(); virtual void g0b4(); virtual void vfn_0x50(); virtual void vfn_0x54();
  virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
  virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
  virtual void vfn_0x78(); virtual void vfn_0x7c();
  // 0x28..0x7c
  virtual void CopyFrom(Deal6CF_006CF3E0 *src);       // 0x80
  virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90();                 // 0x84..0x90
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
    void *mem = operator new(0x80);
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
