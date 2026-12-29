typedef unsigned int uint;
typedef unsigned int undefined4;
undefined4 __fastcall FUN_00579230(int arg1, int _edx, undefined4 arg2);
int __fastcall FUN_005796b0(int arg1, int _edx, uint arg2);

#pragma code_seg(".text$00579230")
undefined4 __fastcall FUN_00579230(int arg1, int _edx, undefined4 arg2)
{
  if (*(int *)(arg1 + 0xd4) == 0) {
    *(undefined4 *)(arg1 + 0xd4) = arg2;
  }
  return *(undefined4 *)(arg1 + 0xd4);
}

#pragma code_seg(".text$005796B0")
int __fastcall FUN_005796b0(int arg1, int _edx, uint arg2)
{
  int i1;
  uint *pu2;
  
  pu2 = *(uint **)(arg1 + 0x58);
  i1 = 0;
  do {
    if (arg2 < *pu2) {
      return i1;
    }
    i1 = i1 + 1;
    pu2 = pu2 + 1;
  } while (i1 < 5);
  return 5;
}
#pragma code_seg()
