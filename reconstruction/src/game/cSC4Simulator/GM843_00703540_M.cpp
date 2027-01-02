#include "SC4MessageIDs.h"
typedef unsigned int uint;
struct DmVar { char d[0x14]; DmVar(int); ~DmVar(); };
struct DmParams {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual char Has(uint, const char*, int); };
struct DmResult {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void Set(uint, const DmVar&); };
struct DmMsg { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual uint GetType();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual int GetA(); virtual DmParams* GetParams();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual DmResult* GetResult(); };
struct DmDate {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual int DayOfWeek(); virtual int Year(); virtual int DayOfYear(); virtual int DayOfMonth();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
  virtual int Month(); virtual void vfn_0x60(); virtual void vfn_0x64(); virtual int Number();
  int x;
};
struct DmBase0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual void Shutdown(); int pad[8]; };
struct DmTarget { virtual void t0(); virtual void t1(); virtual void t2(); virtual bool DoMessage(DmMsg*); };
struct DmSrv {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Unsub(DmTarget*, uint); };
struct DmSim : DmBase0, DmTarget {
  char pad_0x28[0xf0 - 0x28];
  DmDate date;
  DmSrv* srv;
  bool DoMessage(DmMsg* m);
  bool DoCheatCode(int, DmResult*);
};
#pragma code_seg(".text$00703540")
bool DmSim::DoMessage(DmMsg* msg) {
  uint type = msg->GetType();
  DmParams* p = msg->GetParams();
  DmResult* r = msg->GetResult();
  switch (type) {
  case 0x8bac4b43: {
    for (uint i = 0; i < 6; i++) {
      if (p->Has(i, "year", 0)) r->Set(i, DmVar(date.Year()));
      else if (p->Has(i, "month", 0)) r->Set(i, DmVar(date.Month()));
      else if (p->Has(i, "day of month", 0)) r->Set(i, DmVar(date.DayOfMonth()));
      else if (p->Has(i, "day of week", 0)) r->Set(i, DmVar(date.DayOfWeek()));
      else if (p->Has(i, "day of year", 0)) r->Set(i, DmVar(date.DayOfYear()));
      else if (p->Has(i, "number", 0)) r->Set(i, DmVar(date.Number()));
      else return true;
    }
    return true;
  }
  case kSC4MessagePostCityInit:
    srv->Unsub(static_cast<DmTarget*>(this), kSC4MessagePostCityInit);
    Shutdown();
    return true;
  case 0x230e27ac: {
    int a = msg->GetA();
    DoCheatCode(a, msg->GetResult());
  }
  }
  return true;
}
#pragma code_seg()



