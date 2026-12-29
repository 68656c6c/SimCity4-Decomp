//@@block 0055B2C0
typedef unsigned char byte;
int __fastcall FUN_0055b2c0_0055B2C0(int arg1, int _edx, byte arg2);
int FUN_00504e70_0055B2C0(...);

struct Pool_0055B2C0_0055B2C0 { void Free_005579e0(int p); };
extern Pool_0055B2C0_0055B2C0 g_pool_00b0a09c_0055B2C0;
#pragma code_seg(".text$0055B2C0")
int __fastcall FUN_0055b2c0_0055B2C0(int arg1, int _edx, byte arg2)
{
  FUN_00504e70_0055B2C0();
  if (((arg2 & 1) != 0) && (arg1 != 0)) {
    g_pool_00b0a09c_0055B2C0.Free_005579e0(arg1);
  }
  return arg1;
}































































