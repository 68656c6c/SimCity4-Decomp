//@@block 0076E7B0
































































struct W_0076E7B0;
struct B_0076E7B0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
  virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual W_0076E7B0 *GetWin(); };
struct A_0076E7B0 { virtual void s0(); virtual void s1(); virtual void s2(); virtual B_0076E7B0 *Get(); };
void __cdecl SetVis_0076E7B0(W_0076E7B0 *w, unsigned id, bool vis, bool b);
struct P_0076E7B0 { char pad_0xad[0x10]; A_0076E7B0 *a; void SetState(); };
#pragma code_seg(".text$0076E7B0")
void P_0076E7B0::SetState()
{
  W_0076E7B0 *u2 = a->Get()->GetWin();
  SetVis_0076E7B0(u2,0xca1f1d9c,false,false);
  SetVis_0076E7B0(u2,0xea1f1e4d,false,false);
  SetVis_0076E7B0(u2,0xaa1f1ec5,false,false);
  SetVis_0076E7B0(u2,0xea1f1e5e,true,false);
  SetVis_0076E7B0(u2,0x6a61e29f,false,false);
  SetVis_0076E7B0(u2,0xabbaa2d3,false,false);
  return;
}



























