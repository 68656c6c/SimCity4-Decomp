typedef unsigned int undefined4;
undefined4 __fastcall FUN_0054d3c0(int arg1, int _edx, undefined4 arg2);

#pragma code_seg(".text$0054D3C0")
undefined4 __fastcall FUN_0054d3c0(int arg1, int _edx, undefined4 arg2)
{
  undefined4 u1;
  
  u1 = *(undefined4 *)(arg1 + 0xa8c);
  switch(arg2) {
  case 4:
  case 5:
    return 3;
  case 6:
    return 4;
  case 9:
    return 6;
  case 10:
    u1 = 7;
  }
  return u1;
}
#pragma code_seg()
