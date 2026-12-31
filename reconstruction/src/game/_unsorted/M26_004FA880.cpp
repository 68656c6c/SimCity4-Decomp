void  FUN_004fa880(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);

#pragma code_seg(".text$004FA880")
void  FUN_004fa880(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3)
{
  for (; arg1 != arg2; arg1 = arg1 + 3) {
    *arg1 = *arg3;
    arg1[1] = arg3[1];
    arg1[2] = arg3[2];
  }
  return;
}
#pragma code_seg()
