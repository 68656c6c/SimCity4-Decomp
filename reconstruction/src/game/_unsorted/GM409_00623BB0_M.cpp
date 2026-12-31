struct O623BB0_00623BB0 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual float V12(float x);
};
struct S623BB0_00623BB0 {
  char unknown_0x00[0x44];
  O623BB0_00623BB0 *o;
  char pad_0x48[0x2c8 - 0x48];
  float thr;
  unsigned F(char *a);
};
#pragma code_seg(".text$00623BB0")
unsigned S623BB0_00623BB0::F(char *a) {
  unsigned r = 0;
  float *p = (float *)(a + 0xa8);
  int n = 4;
  do {
    float d = p[-0x14] - o->V12(*p);
    if (d > 0.01f) {
      unsigned l = (d < thr) ? 1 : 2;
      if ((int)l > (int)r) r = l;
    }
    p++;
  } while (--n);
  return r;
}
#pragma code_seg()
