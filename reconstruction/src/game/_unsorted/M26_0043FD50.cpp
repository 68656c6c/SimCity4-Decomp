typedef int code(...);
unsigned int __fastcall FUN_0043fd50(int *arg1, int _edx, int arg2);
unsigned int  FUN_00441b20(int *arg1, int *arg2);

#pragma code_seg(".text$0043FD50")
unsigned int __fastcall FUN_0043fd50(int *arg1, int _edx, int arg2)
{
  int i1;
  
  i1 = (**(code **)(*arg1 + 0x2c))();
  if ((i1 != 0) && (i1 == arg2)) {
    return 1;
  }
  return 0;
}

#pragma code_seg(".text$00441B20")
unsigned int  FUN_00441b20(int *arg1, int *arg2)
{
  if ((((*arg1 == *arg2) && (arg1[1] == arg2[1])) && (arg1[2] == arg2[2])) &&
     (arg1[3] == arg2[3])) {
    return 1;
  }
  return 0;
}
#pragma code_seg()
