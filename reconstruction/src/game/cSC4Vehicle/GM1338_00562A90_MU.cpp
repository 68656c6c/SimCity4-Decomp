//@@block 00562A90
typedef unsigned char byte;
int __fastcall FUN_00562a90_00562A90(int arg1, int _edx, byte arg2);
int FUN_00504e70_00562A90(...);


























































struct Pool_00562A90_00562A90 { void Free_0055f600(int p); };
extern Pool_00562A90_00562A90 g_pool_00b0a0f8_00562A90;
#pragma code_seg(".text$00562A90")
int __fastcall FUN_00562a90_00562A90(int arg1, int _edx, byte arg2)
{
  FUN_00504e70_00562A90();
  if (((arg2 & 1) != 0) && (arg1 != 0)) {
    g_pool_00b0a0f8_00562A90.Free_0055f600(arg1);
  }
  return arg1;
}






