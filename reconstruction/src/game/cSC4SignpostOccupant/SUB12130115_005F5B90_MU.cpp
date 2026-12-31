#pragma code_seg(".text$005F5B90")
void __fastcall FUN_005F5B90_005F5B90(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(unsigned int *)(arg2 + 4) = *(unsigned int *)(arg1 + -0x4d4);
  *(unsigned int *)(arg2 + 8) = *(unsigned int *)(arg1 + -0x4d0);
  *(unsigned int *)(arg2 + 0xc) = *(unsigned int *)(arg1 + -0x4cc);
  *(unsigned int *)(arg2 + 0x10) = *(unsigned int *)(arg1 + -0x4c8);
  *(unsigned int *)(arg2 + 0x14) = *(unsigned int *)(arg1 + -0x4c4);
  *(unsigned int *)(arg2 + 0x18) = *(unsigned int *)(arg1 + -0x4c0);
  *(unsigned int *)(arg2 + 0x1c) = *(unsigned int *)(arg1 + -0x4bc);
  *(unsigned int *)(arg2 + 0x20) = *(unsigned int *)(arg1 + -0x4b8);
  *(unsigned int *)(arg2 + 0x24) = *(unsigned int *)(arg1 + -0x4b4);
  *(unsigned int *)(arg2 + 0x28) = *(unsigned int *)(arg1 + -0x4b0);
  *(unsigned int *)(arg2 + 0x2c) = *(unsigned int *)(arg1 + -0x4ac);
  *(unsigned int *)(arg2 + 0x30) = *(unsigned int *)(arg1 + -0x4a8);
  *(unsigned int *)(arg2 + 0x34) = *(unsigned int *)(arg1 + -0x4a4);
  arg2[1] = *(char *)(arg1 + -0x4d7);
  return;
}

#pragma code_seg()
