struct __declspec(novtable) gm1326_A_45D420_0045D420 { virtual void a0_0045D420(); };
struct gm1326_B_45D420_0045D420 { virtual void b0_0045D420(); };
struct gm1326_X_45D420_0045D420 : gm1326_A_45D420_0045D420, gm1326_B_45D420_0045D420 {
  int f8_0045D420;
  int fC_0045D420;
  static void *operator new(unsigned n) { return ::operator new(n); }
  gm1326_X_45D420_0045D420() : f8_0045D420(-1), fC_0045D420(0) {}
  virtual void a0_0045D420(); virtual void b0_0045D420();
};
#pragma code_seg(".text$0045D420")
gm1326_X_45D420_0045D420 *gm1326_New_45D420_0045D420()
{
  return new gm1326_X_45D420_0045D420;
}
#pragma code_seg()




