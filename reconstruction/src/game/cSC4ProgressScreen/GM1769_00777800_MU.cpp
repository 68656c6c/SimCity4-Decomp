#include <string>
#include "cRZString.h"
void RZSTLFree(void *block);
struct IU_00777800 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); };
struct RP_00777800 { IU_00777800 *p; ~RP_00777800() { if (p) p->Release(); } };
struct E20_00777800 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual ~E20_00777800(); int d[4]; };
inline void Dstr_00777800(E20_00777800 *f, E20_00777800 *l) { for (; f != l; ++f) f->~E20_00777800(); }
struct VecE_00777800 { E20_00777800 *b, *e, *c;
  ~VecE_00777800() { Dstr_00777800(b, e); if (b) RZSTLFree(b); } };
struct Buf_00777800 { virtual void f0_00777800(); void *p; int d[3];
  ~Buf_00777800() { if (p) RZSTLFree(p); } };
struct M_A0_00777800 { ~M_A0_00777800(); };
struct __declspec(novtable) B0_00777800 { virtual ~B0_00777800() {} };
struct B4_00777800 { virtual void c0_00777800(); ~B4_00777800(); };
//<<
struct C777_00777800 : B0_00777800, B4_00777800 {
  int f8;
  RP_00777800 r0c, r10, r14, r18, r1c;
  VecE_00777800 v20;
  cRZString a2c[3];
  char pad_0x68[0x98 - 0x68];
  RP_00777800 r98;
  int f9c;
  M_A0_00777800 ma0;
  void Clean_00777800();
  virtual ~C777_00777800();
};
#pragma code_seg(".text$00777800")
C777_00777800::~C777_00777800()
{
  Clean_00777800();
}
#pragma code_seg()
//>>
