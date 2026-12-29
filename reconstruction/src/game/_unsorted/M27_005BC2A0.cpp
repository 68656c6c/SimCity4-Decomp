typedef unsigned int undefined4;
undefined4  FUN_005bc2a0();
undefined4 __fastcall FUN_005bd580(int arg1);
void __fastcall FUN_005bddf0(int *arg1);
void __fastcall FUN_005bea60(int arg1, int _edx, char *arg2);
void __fastcall FUN_005beac0(int arg1, int _edx, char *arg2);
int FUN_0090cf63(...);

#pragma code_seg(".text$005BC2A0")
undefined4  FUN_005bc2a0()
{
  return 5;
}

#pragma code_seg(".text$005BD580")
undefined4 __fastcall FUN_005bd580(int arg1)
{
  if ((*(char *)(arg1 + 0x10) == '\0') && (*(int *)(arg1 + 0x9c) == *(int *)(arg1 + 0xa0)))
  {
    return 0;
  }
  return 1;
}

#pragma code_seg(".text$005BDDF0")
void __fastcall FUN_005bddf0(int *arg1)
{
  int i1;
  int i2;
  
  i1 = arg1[1];
  for (i2 = *arg1; i2 != i1; i2 = i2 + 0x14) {
    if (*(int *)(i2 + 8) != 0) {
      FUN_0090cf63(*(int *)(i2 + 8));
    }
  }
  if (*arg1 != 0) {
    FUN_0090cf63(*arg1);
  }
  return;
}

#pragma code_seg(".text$005BEA60")
void __fastcall FUN_005bea60(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(undefined4 *)(arg2 + 4) = *(undefined4 *)(arg1 + 0x38);
  *(undefined4 *)(arg2 + 8) = *(undefined4 *)(arg1 + 0x3c);
  *(undefined4 *)(arg2 + 0xc) = *(undefined4 *)(arg1 + 0x40);
  *(undefined4 *)(arg2 + 0x10) = *(undefined4 *)(arg1 + 0x44);
  *(undefined4 *)(arg2 + 0x14) = *(undefined4 *)(arg1 + 0x48);
  *(undefined4 *)(arg2 + 0x18) = *(undefined4 *)(arg1 + 0x4c);
  *(undefined4 *)(arg2 + 0x1c) = *(undefined4 *)(arg1 + 0x50);
  *(undefined4 *)(arg2 + 0x20) = *(undefined4 *)(arg1 + 0x54);
  *(undefined4 *)(arg2 + 0x24) = *(undefined4 *)(arg1 + 0x58);
  *(undefined4 *)(arg2 + 0x28) = *(undefined4 *)(arg1 + 0x5c);
  *(undefined4 *)(arg2 + 0x2c) = *(undefined4 *)(arg1 + 0x60);
  *(undefined4 *)(arg2 + 0x30) = *(undefined4 *)(arg1 + 100);
  *(undefined4 *)(arg2 + 0x34) = *(undefined4 *)(arg1 + 0x68);
  arg2[1] = *(char *)(arg1 + 0x35);
  return;
}

#pragma code_seg(".text$005BEAC0")
void __fastcall FUN_005beac0(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(undefined4 *)(arg2 + 4) = *(undefined4 *)(arg1 + 0x70);
  *(undefined4 *)(arg2 + 8) = *(undefined4 *)(arg1 + 0x74);
  *(undefined4 *)(arg2 + 0xc) = *(undefined4 *)(arg1 + 0x78);
  *(undefined4 *)(arg2 + 0x10) = *(undefined4 *)(arg1 + 0x7c);
  *(undefined4 *)(arg2 + 0x14) = *(undefined4 *)(arg1 + 0x80);
  *(undefined4 *)(arg2 + 0x18) = *(undefined4 *)(arg1 + 0x84);
  *(undefined4 *)(arg2 + 0x1c) = *(undefined4 *)(arg1 + 0x88);
  *(undefined4 *)(arg2 + 0x20) = *(undefined4 *)(arg1 + 0x8c);
  *(undefined4 *)(arg2 + 0x24) = *(undefined4 *)(arg1 + 0x90);
  *(undefined4 *)(arg2 + 0x28) = *(undefined4 *)(arg1 + 0x94);
  *(undefined4 *)(arg2 + 0x2c) = *(undefined4 *)(arg1 + 0x98);
  *(undefined4 *)(arg2 + 0x30) = *(undefined4 *)(arg1 + 0x9c);
  *(undefined4 *)(arg2 + 0x34) = *(undefined4 *)(arg1 + 0xa0);
  arg2[1] = *(char *)(arg1 + 0x6d);
  return;
}
#pragma code_seg()
