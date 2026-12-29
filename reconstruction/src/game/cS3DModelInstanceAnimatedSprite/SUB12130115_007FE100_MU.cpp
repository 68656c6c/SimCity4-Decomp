typedef unsigned int undefined4;

#pragma code_seg(".text$007FE100")
void __fastcall FUN_007FE100_007FE100(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(undefined4 *)(arg2 + 4) = *(undefined4 *)(arg1 + -0x134);
  *(undefined4 *)(arg2 + 8) = *(undefined4 *)(arg1 + -0x130);
  *(undefined4 *)(arg2 + 0xc) = *(undefined4 *)(arg1 + -0x12c);
  *(undefined4 *)(arg2 + 0x10) = *(undefined4 *)(arg1 + -0x128);
  *(undefined4 *)(arg2 + 0x14) = *(undefined4 *)(arg1 + -0x124);
  *(undefined4 *)(arg2 + 0x18) = *(undefined4 *)(arg1 + -0x120);
  *(undefined4 *)(arg2 + 0x1c) = *(undefined4 *)(arg1 + -0x11c);
  *(undefined4 *)(arg2 + 0x20) = *(undefined4 *)(arg1 + -0x118);
  *(undefined4 *)(arg2 + 0x24) = *(undefined4 *)(arg1 + -0x114);
  *(undefined4 *)(arg2 + 0x28) = *(undefined4 *)(arg1 + -0x110);
  *(undefined4 *)(arg2 + 0x2c) = *(undefined4 *)(arg1 + -0x10c);
  *(undefined4 *)(arg2 + 0x30) = *(undefined4 *)(arg1 + -0x108);
  *(undefined4 *)(arg2 + 0x34) = *(undefined4 *)(arg1 + -0x104);
  arg2[1] = *(char *)(arg1 + -0x137);
  return;
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
