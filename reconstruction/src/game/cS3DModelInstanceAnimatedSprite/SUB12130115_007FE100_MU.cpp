#pragma code_seg(".text$007FE100")
void __fastcall FUN_007FE100_007FE100(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(unsigned int *)(arg2 + 4) = *(unsigned int *)(arg1 + -0x134);
  *(unsigned int *)(arg2 + 8) = *(unsigned int *)(arg1 + -0x130);
  *(unsigned int *)(arg2 + 0xc) = *(unsigned int *)(arg1 + -0x12c);
  *(unsigned int *)(arg2 + 0x10) = *(unsigned int *)(arg1 + -0x128);
  *(unsigned int *)(arg2 + 0x14) = *(unsigned int *)(arg1 + -0x124);
  *(unsigned int *)(arg2 + 0x18) = *(unsigned int *)(arg1 + -0x120);
  *(unsigned int *)(arg2 + 0x1c) = *(unsigned int *)(arg1 + -0x11c);
  *(unsigned int *)(arg2 + 0x20) = *(unsigned int *)(arg1 + -0x118);
  *(unsigned int *)(arg2 + 0x24) = *(unsigned int *)(arg1 + -0x114);
  *(unsigned int *)(arg2 + 0x28) = *(unsigned int *)(arg1 + -0x110);
  *(unsigned int *)(arg2 + 0x2c) = *(unsigned int *)(arg1 + -0x10c);
  *(unsigned int *)(arg2 + 0x30) = *(unsigned int *)(arg1 + -0x108);
  *(unsigned int *)(arg2 + 0x34) = *(unsigned int *)(arg1 + -0x104);
  arg2[1] = *(char *)(arg1 + -0x137);
  return;
}

#pragma code_seg()
