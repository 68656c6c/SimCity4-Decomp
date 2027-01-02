#include "gzcom.h"
struct IColor_0082B080 : cIGZUnknown { virtual void c3_0082B080(); virtual bool GetColor(unsigned char *r, unsigned char *g, unsigned char *b, unsigned char *a); };
struct Dev_0082B080 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void f0_0082B080();
  virtual void SetColor(unsigned c);
};
template <class T> struct RP_0082B080 {
    T *p;
    RP_0082B080() : p(0) {}
    ~RP_0082B080() { if (p) p->Release(); }
    T *operator->() const { return p; }
};
struct C82B_0082B080 { int m0; Dev_0082B080 *dev; void SetBltShader(cIGZUnknown *src); };
#pragma code_seg(".text$0082B080")
void C82B_0082B080::SetBltShader(cIGZUnknown *src)
{
    RP_0082B080<IColor_0082B080> q;
    if (src->QueryInterface(0x86d72b57, (void **)&q)) {
        unsigned char r, g, b, a;
        if (q->GetColor(&r, &g, &b, &a))
            dev->SetColor((((((a << 8) + r) << 8) + g) << 8) + b);
        else
            dev->SetColor(0xffffffff);
    } else
        dev->SetColor(0xffffffff);
}
#pragma code_seg()
