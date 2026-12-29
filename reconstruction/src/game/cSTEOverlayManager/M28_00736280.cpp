typedef unsigned int undefined4;
void  FUN_00736280(undefined4 *arg1, undefined4 *arg2);

#pragma code_seg(".text$00736280")
void  FUN_00736280(undefined4 *arg1, undefined4 *arg2)
{
  if (arg1 != (undefined4 *)0x0) {
    *arg1 = *arg2;
    arg1[1] = arg2[1];
    arg1[2] = arg2[2];
    arg1[3] = arg2[3];
    arg1[4] = arg2[4];
    arg1[5] = arg2[5];
    arg1[6] = arg2[6];
    arg1[7] = arg2[7];
    arg1[8] = arg2[8];
    arg1[9] = arg2[9];
    arg1[10] = arg2[10];
    arg1[0xb] = arg2[0xb];
  }
  return;
}
#pragma code_seg()
