#include "cS3DVector3.h"
struct O546CC0_00546CC0 {
  virtual void a1a(); virtual void a1b(); virtual void a1c(); virtual void a1d();
  virtual void a2a(); virtual void a2b(); virtual void a2c(); virtual void a2d();
  virtual void a3a(); virtual void a3b(); virtual void a3c(); virtual void a3d();
  virtual void a4a(); virtual void a4b(); virtual void a4c(); virtual void a4d();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
  virtual void d1_00546CC0(); virtual void d2_00546CC0();
  virtual int V26();
};
struct G546CC0_00546CC0 { char unknown_0x00[0x54]; cS3DVector3 p; };
extern G546CC0_00546CC0 *DAT_00b43dd8_00546CC0;
struct T546CC0_00546CC0 {
  virtual void a1a(); virtual void a1b(); virtual void a1c(); virtual void a1d();
  virtual void a2a(); virtual void a2b(); virtual void a2c(); virtual void a2d();
  virtual void a3a(); virtual void a3b(); virtual void a3c(); virtual void a3d();
  virtual void a4a(); virtual void a4b(); virtual void a4c(); virtual void a4d();
  virtual void V16_00546CC0(int a, cS3DVector3 *v);
  char unknown_0x04[0x26c];
  O546CC0_00546CC0 *o;
  void F509660_00546CC0(int a, int b);
  void F(int a, int b);
};
#pragma code_seg(".text$00546CC0")
void T546CC0_00546CC0::F(int a, int b)
{
    F509660_00546CC0(a, b);
    if (1 == o->V26())
    {
        cS3DVector3 v = -DAT_00b43dd8_00546CC0->p;
        V16_00546CC0(0, &v);
    }
}
#pragma code_seg()
