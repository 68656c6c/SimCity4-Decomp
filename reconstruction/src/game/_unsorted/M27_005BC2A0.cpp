unsigned int  FUN_005bc2a0();
unsigned int __fastcall FUN_005bd580(int arg1);
void __fastcall FUN_005bddf0(int *arg1);
void __fastcall FUN_005bea60(int arg1, int _edx, char *arg2);
void __fastcall FUN_005beac0(int arg1, int _edx, char *arg2);
void RZSTLFree(void *block);

#pragma code_seg(".text$005BC2A0")
unsigned int  FUN_005bc2a0()
{
  return 5;
}

#pragma code_seg(".text$005BD580")
unsigned int __fastcall FUN_005bd580(int arg1)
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
      RZSTLFree((void *)*(int *)(i2 + 8));
    }
  }
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  return;
}

#pragma code_seg(".text$005BEA60")
void __fastcall FUN_005bea60(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(unsigned int *)(arg2 + 4) = *(unsigned int *)(arg1 + 0x38);
  *(unsigned int *)(arg2 + 8) = *(unsigned int *)(arg1 + 0x3c);
  *(unsigned int *)(arg2 + 0xc) = *(unsigned int *)(arg1 + 0x40);
  *(unsigned int *)(arg2 + 0x10) = *(unsigned int *)(arg1 + 0x44);
  *(unsigned int *)(arg2 + 0x14) = *(unsigned int *)(arg1 + 0x48);
  *(unsigned int *)(arg2 + 0x18) = *(unsigned int *)(arg1 + 0x4c);
  *(unsigned int *)(arg2 + 0x1c) = *(unsigned int *)(arg1 + 0x50);
  *(unsigned int *)(arg2 + 0x20) = *(unsigned int *)(arg1 + 0x54);
  *(unsigned int *)(arg2 + 0x24) = *(unsigned int *)(arg1 + 0x58);
  *(unsigned int *)(arg2 + 0x28) = *(unsigned int *)(arg1 + 0x5c);
  *(unsigned int *)(arg2 + 0x2c) = *(unsigned int *)(arg1 + 0x60);
  *(unsigned int *)(arg2 + 0x30) = *(unsigned int *)(arg1 + 100);
  *(unsigned int *)(arg2 + 0x34) = *(unsigned int *)(arg1 + 0x68);
  arg2[1] = *(char *)(arg1 + 0x35);
  return;
}

#pragma code_seg(".text$005BEAC0")
void __fastcall FUN_005beac0(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(unsigned int *)(arg2 + 4) = *(unsigned int *)(arg1 + 0x70);
  *(unsigned int *)(arg2 + 8) = *(unsigned int *)(arg1 + 0x74);
  *(unsigned int *)(arg2 + 0xc) = *(unsigned int *)(arg1 + 0x78);
  *(unsigned int *)(arg2 + 0x10) = *(unsigned int *)(arg1 + 0x7c);
  *(unsigned int *)(arg2 + 0x14) = *(unsigned int *)(arg1 + 0x80);
  *(unsigned int *)(arg2 + 0x18) = *(unsigned int *)(arg1 + 0x84);
  *(unsigned int *)(arg2 + 0x1c) = *(unsigned int *)(arg1 + 0x88);
  *(unsigned int *)(arg2 + 0x20) = *(unsigned int *)(arg1 + 0x8c);
  *(unsigned int *)(arg2 + 0x24) = *(unsigned int *)(arg1 + 0x90);
  *(unsigned int *)(arg2 + 0x28) = *(unsigned int *)(arg1 + 0x94);
  *(unsigned int *)(arg2 + 0x2c) = *(unsigned int *)(arg1 + 0x98);
  *(unsigned int *)(arg2 + 0x30) = *(unsigned int *)(arg1 + 0x9c);
  *(unsigned int *)(arg2 + 0x34) = *(unsigned int *)(arg1 + 0xa0);
  arg2[1] = *(char *)(arg1 + 0x6d);
  return;
}
#pragma code_seg()
