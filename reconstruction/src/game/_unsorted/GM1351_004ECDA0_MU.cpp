//@@block 004ECDA0
typedef unsigned int undefined4;
undefined4  FUN_004ecda0_004ECDA0(int *arg1, int *arg2);













struct S_004ECDA0_004ECDA0 { virtual void v0_004ECDA0(); virtual void v1_004ECDA0(); virtual void v2_004ECDA0(); virtual void v3(); virtual int Get(int id, int def); };
struct D_004ECDA0_004ECDA0 { virtual void v0_004ECDA0(); virtual void v1_004ECDA0(); virtual void v2_004ECDA0(); virtual void Set(int id, int val); };
#pragma code_seg(".text$004ECDA0")
bool __stdcall FUN_004ecda0_004ECDA0(S_004ECDA0_004ECDA0 *src, D_004ECDA0_004ECDA0 *dst)
{
  dst->Set(0x13, src->Get(0x13, 1));
  dst->Set(0x19, src->Get(0x19, 1));
  dst->Set(0x1a, src->Get(0x1a, 1));
  dst->Set(0x1b, src->Get(0x1b, 1));
  dst->Set(0x23, src->Get(0x23, 1));
  dst->Set(0x24, src->Get(0x24, 1));
  dst->Set(0x25, src->Get(0x25, 1));
  dst->Set(0x26, src->Get(0x26, 1));
  dst->Set(0x33, src->Get(0x33, 1));
  return true;
}
























































