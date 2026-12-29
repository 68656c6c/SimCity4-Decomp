typedef unsigned char byte;
typedef unsigned char undefined1;
typedef unsigned int undefined4;
void  FUN_00818450(int *arg1, int *arg2);
int FUN_0081aa00(...);
undefined4 __fastcall FUN_0081abc0(undefined4 arg1, int _edx, byte arg2);
undefined4 __fastcall FUN_0081d150(undefined4 arg1, int _edx, byte arg2);
int * __fastcall FUN_0081d200(int *arg1);
int FUN_005e5620(...);
int FUN_0090cf54(...);
int FUN_0090cf63(...);
int FUN_00918c70(...);

#pragma code_seg(".text$00818450")
void  FUN_00818450(int *arg1, int *arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 6) {
    if (arg1[3] != 0) {
      FUN_0090cf63(arg1[3]);
    }
    if (*arg1 != 0) {
      FUN_0090cf63(*arg1);
    }
  }
  return;
}

#pragma code_seg(".text$0081ABC0")
undefined4 __fastcall FUN_0081abc0(undefined4 arg1, int _edx, byte arg2)
{
  FUN_0081aa00();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0081D150")
undefined4 __fastcall FUN_0081d150(undefined4 arg1, int _edx, byte arg2)
{
  FUN_00918c70();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0081D200")
int * __fastcall FUN_0081d200(int *arg1)
{
  undefined1 *pu1;
  
  *arg1 = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x38);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(undefined4 *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  return arg1;
}
#pragma code_seg()
