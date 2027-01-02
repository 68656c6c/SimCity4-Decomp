#include "cS3DVector3.h"
#include "SC4MessageIDs.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct IRect { int x0, y0, x1, y1; };
struct P { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual bool Is(unsigned id); };
struct Src { virtual bool Query(unsigned id, P **out);
    virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3 *v); };
struct Msg {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual unsigned Type();
  virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual unsigned Sub();
  virtual Src *GetSrc();
  virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual int *Val();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual unsigned Kind();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual unsigned Mode();
};
struct Cell {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void Act();
  virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
  virtual void vfn_0x34();
  virtual void GetRect(IRect *r);
  virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
  virtual void vfn_0x4c(); virtual void vfn_0x50();
  virtual void GetPos(int *x, int *y);
  virtual void vfn_0x58(); virtual int Flags();
  virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
  virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78();
  virtual int Type();
};
struct Row { Cell **b; int *e; int *c; };
struct Obj { virtual void vfn_0x00(); virtual void AddRef(); virtual void vfn_0x08(); virtual void Init(); };
struct NetMgr {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual Obj *Make(int a, int b); };
extern "C" Obj *FUN_00602160();
extern "C" NetMgr *FUN_00602680();
struct Cx { V64 V16 V4 V4 V4 V1 V1 V1 virtual void Find(float x, float z, int *a, int *b); };
struct Mid {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void Select(Cell *c); };
struct Has {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual bool Check(int t); };
struct Outer {
  void FUN_0072c8e0();
  void FUN_0072be50();
  bool FUN_0072d440(int x, int y, int w, int h, int f);
  void FUN_00732450(Src *s);
  void FUN_00731f60(Src *s);
};
struct Zd {
  char pad_u1[9];
  char b9;
  char pad_u2[0x12];
  Cx *cx;
  int m20;
  int m24;
  char pad_0x28[8];
  Obj *m30;
  char pad_0x34[4];
  Has *m38;
  Obj *m3c;
  Obj *m40;
  Obj *m44;
  char pad_0x48[4];
  Row *m4c;
  char pad_0x50[0x48];
  int m98;
  char pad_0x9c[0x30];
  int mcc;
  bool DoMessage(Msg *msg);
};
#pragma code_seg(".text$007328D0")
bool Zd::DoMessage(Msg *msg)
{
  switch (msg->Type()) {
  case kSC4MessagePostCityInit: {
    if (!m30) {
      m30 = FUN_00602160();
      m30->AddRef();
    }
    if (!m40) {
      m40 = FUN_00602680()->Make(3, 1);
      m40->AddRef();
      m40->Init();
    }
    if (!m3c) {
      m3c = FUN_00602680()->Make(0xb, 1);
      m3c->AddRef();
      m3c->Init();
    }
    if (!m44) {
      m44 = FUN_00602680()->Make(0, 1);
      m44->AddRef();
      m44->Init();
    }
    if (!b9) break;
    for (int x = 0; x < m20; x++) {
      for (int y = 0; y < m24; y++) {
        Cell *c = m4c[x].b[y];
        if (c) {
          int cx_, cy_;
          c->GetPos(&cx_, &cy_);
          if (x == cx_ && y == cy_)
            c->Act();
        }
      }
    }
    return true;
  }
  case 0x230e27ac:
    if (msg->Sub() == 0x8929e68e) {
      ((Outer *)((char *)this - 8))->FUN_0072c8e0();
      return true;
    }
    if (msg->Sub() == 0x4ab569c9) {
      ((Outer *)((char *)this - 8))->FUN_0072be50();
      return true;
    }
    break;
  case kSC4MessageInsertOccupant: {
    if (msg->Kind() != 0xc772bf98) break;
    Src *s = msg->GetSrc();
    P *p = 0;
    char go = 1;
    if (s->Query(0xa821ef94, &p)) {
      if (p->Is(0x80200090))
        go = 0;
      p->Release();
      if (!go) break;
    }
    cS3DVector3 v;
    s->GetPos(&v);
    Cell *c;
    {
    int cellX, cellZ;
    cx->Find(v.x, v.z, &cellX, &cellZ);
    c = m4c[cellX].b[cellZ];
    }
    if (c) {
      IRect r;
      c->GetRect(&r);
      int fl = c->Flags();
      m98 = c->Type();
      ((Mid *)((char *)this - 4))->Select(c);
      if (m38->Check(m98))
        ((Outer *)((char *)this - 8))->FUN_0072d440(r.x0, r.y0, r.x1 - r.x0 + 1, r.y1 - r.y0 + 1, fl);
      m98 = 0;
    }
    switch (msg->Mode()) {
    case 3:
      ((Outer *)((char *)this - 8))->FUN_00732450(s);
      return true;
    case 1:
    case 2:
      ((Outer *)((char *)this - 8))->FUN_00731f60(s);
      return true;
    }
    break;
  }
  case kSC4MessageViewZRChange3:
    mcc = *msg->Val();
    break;
  }
  return true;
}
#pragma code_seg()





