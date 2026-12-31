struct IV_00652B60_00652B60 { virtual void iv0_00652B60(); };
struct B0_00652B60_00652B60 { virtual void b0_00652B60(); };
struct B1_00652B60_00652B60 { virtual void b1_00652B60(); };
struct B2_00652B60_00652B60 { virtual void b2_00652B60(); int x[4]; };
struct B3_00652B60_00652B60 { virtual void b3_00652B60(); int x[5]; };
struct B4_00652B60_00652B60 { virtual void b4_00652B60(); };
struct B5_00652B60_00652B60 { virtual void b5_00652B60(); };
struct U_00652B60_00652B60 : B0_00652B60_00652B60, B1_00652B60_00652B60, B2_00652B60_00652B60, B3_00652B60_00652B60, B4_00652B60_00652B60, B5_00652B60_00652B60, virtual IV_00652B60_00652B60 {
  char unknown_0x40[0x208];
  virtual void iv0_00652B60();
  U_00652B60_00652B60();
  ~U_00652B60_00652B60();
};
struct D_00652B60_00652B60 : U_00652B60_00652B60 {
  virtual void iv0_00652B60(); virtual void b0_00652B60(); virtual void b1_00652B60(); virtual void b2_00652B60(); virtual void b3_00652B60(); virtual void b4_00652B60(); virtual void b5_00652B60();
  ~D_00652B60_00652B60() {}
  D_00652B60_00652B60 *FUN_00652b60_00652B60(unsigned char arg2);
};
#pragma code_seg(".text$00652B60")
D_00652B60_00652B60 *D_00652B60_00652B60::FUN_00652b60_00652B60(unsigned char arg2)
{
  D_00652B60_00652B60::~D_00652B60_00652B60();
  if ((arg2 & 1) != 0) {
    operator delete(this);
  }
  return this;
}
#pragma code_seg()



