typedef unsigned int undefined4;
void  FUN_004fa880(undefined4 *arg1, undefined4 *arg2, undefined4 *arg3);

#pragma code_seg(".text$004FA880")
void  FUN_004fa880(undefined4 *arg1, undefined4 *arg2, undefined4 *arg3)
{
  for (; arg1 != arg2; arg1 = arg1 + 3) {
    *arg1 = *arg3;
    arg1[1] = arg3[1];
    arg1[2] = arg3[2];
  }
  return;
}
#pragma code_seg()
