typedef unsigned int undefined4;
int  FUN_00496590(int arg1, int arg2, int arg3);
void  FUN_00496810(undefined4 *arg1, undefined4 *arg2);

#pragma code_seg(".text$00496590")
int  FUN_00496590(int arg1, int arg2, int arg3)
{
  return (arg2 * 0x10 + arg3) * 0x10 + arg1;
}

#pragma code_seg(".text$00496810")
void  FUN_00496810(undefined4 *arg1, undefined4 *arg2)
{
  if (arg1 != (undefined4 *)0x0) {
    *arg1 = *arg2;
  }
  return;
}
#pragma code_seg()
