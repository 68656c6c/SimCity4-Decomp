//@@block 00706390
typedef unsigned char undefined1;
typedef unsigned int undefined4;
int __fastcall FUN_00706390(int arg1);
int FUN_0090cf54(...);

















































#pragma code_seg(".text$00706390")
int __fastcall FUN_00706390(int arg1)
{
  undefined1 *pu1;
  
  *(undefined4 *)(arg1 + 0x4c) = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x14);
  *(undefined1 **)(arg1 + 0x4c) = pu1;
  *(undefined4 *)(arg1 + 0x50) = 0;
  *pu1 = 0;
  *(undefined4 *)(*(int *)(arg1 + 0x4c) + 4) = 0;
  *(int *)(*(int *)(arg1 + 0x4c) + 8) = *(int *)(arg1 + 0x4c);
  *(int *)(*(int *)(arg1 + 0x4c) + 0xc) = *(int *)(arg1 + 0x4c);
  *(undefined4 *)(arg1 + 0x58) = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x14);
  *(undefined1 **)(arg1 + 0x58) = pu1;
  *(undefined4 *)(arg1 + 0x5c) = 0;
  *pu1 = 0;
  *(undefined4 *)(*(int *)(arg1 + 0x58) + 4) = 0;
  *(int *)(*(int *)(arg1 + 0x58) + 8) = *(int *)(arg1 + 0x58);
  *(int *)(*(int *)(arg1 + 0x58) + 0xc) = *(int *)(arg1 + 0x58);
  {
  undefined4 *v = (undefined4 *)(arg1 + 100);
  v[0] = 0;
  v[1] = 0;
  v[2] = 0;
  }
  {
  *(undefined4 *)(arg1 + 0x8c) = 0;
  pu1 = (undefined1 *)FUN_0090cf54(0x18);
  *(undefined1 **)(arg1 + 0x8c) = pu1;
  *(undefined4 *)(arg1 + 0x90) = 0;
  *pu1 = 0;
  *(undefined4 *)(*(int *)(arg1 + 0x8c) + 4) = 0;
  *(int *)(*(int *)(arg1 + 0x8c) + 8) = *(int *)(arg1 + 0x8c);
  *(int *)(*(int *)(arg1 + 0x8c) + 0xc) = *(int *)(arg1 + 0x8c);
  }
  return arg1;
}

































