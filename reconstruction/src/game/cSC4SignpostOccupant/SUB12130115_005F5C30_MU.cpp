typedef unsigned char undefined1;
typedef unsigned int undefined4;

#pragma code_seg(".text$005F5C30")
void __fastcall FUN_005F5C30_005F5C30(int arg1, int _edx, int arg2)
{
  *(char *)(arg1 + -0x4d8) = *(char *)(arg1 + -0x4d8) + '\x01';
  *(undefined4 *)(arg1 + -0x4d4) = *(undefined4 *)(arg2 + 4);
  *(undefined4 *)(arg1 + -0x4d0) = *(undefined4 *)(arg2 + 8);
  *(undefined4 *)(arg1 + -0x4cc) = *(undefined4 *)(arg2 + 0xc);
  *(undefined4 *)(arg1 + -0x4c8) = *(undefined4 *)(arg2 + 0x10);
  *(undefined4 *)(arg1 + -0x4c4) = *(undefined4 *)(arg2 + 0x14);
  *(undefined4 *)(arg1 + -0x4c0) = *(undefined4 *)(arg2 + 0x18);
  *(undefined4 *)(arg1 + -0x4bc) = *(undefined4 *)(arg2 + 0x1c);
  *(undefined4 *)(arg1 + -0x4b8) = *(undefined4 *)(arg2 + 0x20);
  *(undefined4 *)(arg1 + -0x4b4) = *(undefined4 *)(arg2 + 0x24);
  *(undefined4 *)(arg1 + -0x4b0) = *(undefined4 *)(arg2 + 0x28);
  *(undefined4 *)(arg1 + -0x4ac) = *(undefined4 *)(arg2 + 0x2c);
  *(undefined4 *)(arg1 + -0x4a8) = *(undefined4 *)(arg2 + 0x30);
  *(undefined4 *)(arg1 + -0x4a4) = *(undefined4 *)(arg2 + 0x34);
  *(undefined1 *)(arg1 + -0x4d7) = *(undefined1 *)(arg2 + 1);
  return;
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
