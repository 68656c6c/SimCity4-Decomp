typedef unsigned int undefined4;

#pragma code_seg(".text$005F5B90")
void __fastcall FUN_005F5B90_005F5B90(int arg1, int _edx, char *arg2)
{
  *arg2 = *arg2 + '\x01';
  *(undefined4 *)(arg2 + 4) = *(undefined4 *)(arg1 + -0x4d4);
  *(undefined4 *)(arg2 + 8) = *(undefined4 *)(arg1 + -0x4d0);
  *(undefined4 *)(arg2 + 0xc) = *(undefined4 *)(arg1 + -0x4cc);
  *(undefined4 *)(arg2 + 0x10) = *(undefined4 *)(arg1 + -0x4c8);
  *(undefined4 *)(arg2 + 0x14) = *(undefined4 *)(arg1 + -0x4c4);
  *(undefined4 *)(arg2 + 0x18) = *(undefined4 *)(arg1 + -0x4c0);
  *(undefined4 *)(arg2 + 0x1c) = *(undefined4 *)(arg1 + -0x4bc);
  *(undefined4 *)(arg2 + 0x20) = *(undefined4 *)(arg1 + -0x4b8);
  *(undefined4 *)(arg2 + 0x24) = *(undefined4 *)(arg1 + -0x4b4);
  *(undefined4 *)(arg2 + 0x28) = *(undefined4 *)(arg1 + -0x4b0);
  *(undefined4 *)(arg2 + 0x2c) = *(undefined4 *)(arg1 + -0x4ac);
  *(undefined4 *)(arg2 + 0x30) = *(undefined4 *)(arg1 + -0x4a8);
  *(undefined4 *)(arg2 + 0x34) = *(undefined4 *)(arg1 + -0x4a4);
  arg2[1] = *(char *)(arg1 + -0x4d7);
  return;
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
