#include "cISC4City.h"
#include "SC4Rect.h"
typedef unsigned int uint; typedef unsigned char uchar;
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4

struct Vec3_00551730 { float x, y, z; void Set(float a){x=a;y=a;z=a;} };
struct Ident_00551730 { int a, b; };
struct Clk_00551730 { char d[4]; uint FUN_00431db0(); };
struct Auto_00551730 {
  V4 V1 V1 V1 virtual void GetPos(Vec3_00551730*);
  V16 V4 V1 V1
  virtual void SetFlag(uint, int);
  V16 V16 V16 V1
  virtual void Route(Vec3_00551730*, int);
  V16 V16 V16 V4 V4 V4 V1
  virtual char CanStart(int);
  V16 V1
  virtual void Start();
  char pad[0x228];
  Clk_00551730 clk;
};
struct Path {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
  virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void Add(int);
  virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void SetClock(Clk_00551730*);
  virtual void SetMode(int);
  virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
  virtual void SetMask(int, int);
  virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
  virtual void SetFlag(int);
  virtual void SetStart(SC4Rect<int32_t>);
  virtual void SetEnd(SC4Rect<int32_t>);
  virtual void vfn_0x54(); virtual void vfn_0x58();
  virtual int Find();
};
struct PathSys_00551730 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual void Get(Path**); };
extern cISC4City* DAT_00b43cec_00551730;
extern float DAT_00b2293c_00551730;
__forceinline int CellOf_00551730(float v) {
  float x = v * 0.0625f;
  float t = (x - 0.5f) + 12582912.0f;
  int i = *(int*)&t - 0x4b400000;
  int j = i + 1;
  *(int*)&t = j;
  if ((float)*(int*)&t == x) i = j;
  return i;
}
struct Mgr_00551730 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
  virtual char ToWorld_00551730(Ident_00551730*, Vec3_00551730*);
  virtual char ToRect_00551730(Ident_00551730*, SC4Rect<int32_t>*);
  char pad[0xa84];
  PathSys_00551730* paths;
  int pad2;
  unsigned bit;
  char FUN_0054d150_00551730(Auto_00551730*);
  Auto_00551730* Dispatch(Auto_00551730* a, Ident_00551730* from, Ident_00551730* to, uint flag, uchar minT);
};
#pragma code_seg(".text$00551730")
Auto_00551730* Mgr_00551730::Dispatch(Auto_00551730* a, Ident_00551730* from, Ident_00551730* to, uint flag, uchar minT)
{
    Auto_00551730* result = 0;
    SC4Rect<int32_t> r1;
    Vec3_00551730 pos;
    if (!a) return 0;
    if (!ToRect_00551730(from, &r1)) {
        a->GetPos(&pos);
        cISC4City* g = DAT_00b43cec_00551730;
        if (!g) return 0;
        int cx = CellOf_00551730(pos.x);
        r1.right = cx; r1.left = cx;
        int cz = CellOf_00551730(pos.z);
        r1.bottom = cz; r1.top = cz;
        if (cx < 0 || r1.right >= g->CellCountX()) return 0;
        if (r1.top < 0 || r1.bottom >= g->CellCountZ()) return 0;
    }
    SC4Rect<int32_t> r2;
    if (!ToRect_00551730(to, &r2)) return 0;
    Path* p = 0;
    paths->Get(&p);
    if (!p) return 0;
    if (!FUN_0054d150_00551730(a)) return 0;
    a->SetFlag(flag, 1);
    int mask = 1 << bit;
    p->SetStart(r1); p->SetMask(mask, 1); p->SetFlag(0); p->Add(1); p->Add(2); p->Add(0x10);
    p->SetMode(3); p->SetClock(&a->clk); p->SetEnd(r2); a->SetFlag(4, 0);
    if (p->Find() == 1 && a->clk.FUN_00431db0() >= minT && a->CanStart(0)) {
        a->SetFlag(0x40, 1); a->SetFlag(0x2000, 0); a->SetFlag(0x100, 0); a->SetFlag(0x200, 0); a->SetFlag(0x20, 0);
        a->Start();
        pos.Set(DAT_00b2293c_00551730);
        result = a;
        if (ToWorld_00551730(to, &pos)) { int x = 0; if (from->a == 0) x = from->b; a->Route(&pos, x); }
    }
    p->Release();
    return result;
}
#pragma code_seg()
