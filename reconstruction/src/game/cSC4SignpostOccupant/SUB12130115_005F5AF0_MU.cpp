typedef unsigned int undefined4;

#pragma code_seg(".text$005F5AF0")
void __fastcall FUN_005F5AF0_005F5AF0(int arg1, int _edx, undefined4 *arg2)
{
  arg2[3] = *(undefined4 *)(arg1 + -0x494);
  arg2[4] = *(undefined4 *)(arg1 + -0x490);
  arg2[5] = *(undefined4 *)(arg1 + -0x48c);
  *arg2 = *(undefined4 *)(arg1 + -0x4a0);
  arg2[1] = *(undefined4 *)(arg1 + -0x49c);
  arg2[2] = *(undefined4 *)(arg1 + -0x498);
  return;
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
