typedef unsigned int uint;
typedef int code();
typedef int bool; typedef unsigned short wchar_t;
void __fastcall RemoveTransparency(int param_1);































#pragma code_seg(".text$00826A30")
void __fastcall RemoveTransparency(int param_1)
{
  *(uint *)(param_1 + 0x28) = *(uint *)(param_1 + 0x28) & 0xfffffffd;
  if (*(int **)(param_1 + 0x48) != (int *)0x0) {
                    /* WARNING: Could not recover jumptable at 0x00826a3d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(**(int **)(param_1 + 0x48) + 0x20))();
    return;
  }
  return;
}








