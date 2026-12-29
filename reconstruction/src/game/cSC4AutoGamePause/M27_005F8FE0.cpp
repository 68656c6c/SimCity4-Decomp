typedef unsigned char byte;
typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4; typedef unsigned long long undefined8;
undefined4  FUN_005f8fe0(char arg1);
int FUN_005f91c0(...);
undefined1 * __fastcall FUN_005f9320(undefined1 *arg1, int _edx, undefined4 arg2, undefined4 arg3, undefined4 arg4, undefined4 arg5);
undefined4 __fastcall FUN_005f94f0(undefined4 arg1, int _edx, byte arg2);
undefined2 __fastcall FUN_005fd610(int arg1);
undefined8 __fastcall FUN_005fd620(int arg1);
int FUN_005e5620(...);
int FUN_009abf83(...);

#pragma code_seg(".text$005F8FE0")
undefined4  FUN_005f8fe0(char arg1)
{
  if ((arg1 != '\\') && (arg1 != '/')) {
    return 0;
  }
  return 1;
}

#pragma code_seg(".text$005F9320")
undefined1 * __fastcall FUN_005f9320(undefined1 *arg1, int _edx, undefined4 arg2, undefined4 arg3, undefined4 arg4, undefined4 arg5)
{
  *arg1 = (char)arg2;
  arg1[1] = (char)arg3;
  arg1[2] = (char)arg4;
  arg1[3] = (char)arg5;
  FUN_005f91c0(1,arg2,arg3,arg4,arg5);
  return arg1;
}

#pragma code_seg(".text$005F94F0")
undefined4 __fastcall FUN_005f94f0(undefined4 arg1, int _edx, byte arg2)
{
  FUN_009abf83();
  if ((arg2 & 1) != 0) {
    FUN_005e5620(arg1);
  }
  return arg1;
}

#pragma code_seg(".text$005FD610")
undefined2 __fastcall FUN_005fd610(int arg1)
{
  return *(undefined2 *)(arg1 + 4);
}

#pragma code_seg(".text$005FD620")
undefined8 __fastcall FUN_005fd620(int arg1)
{
  return *(undefined8 *)(arg1 + 4);
}
#pragma code_seg()
