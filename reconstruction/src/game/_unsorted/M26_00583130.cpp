void __fastcall FUN_00583130(int arg1);
int FUN_0090cf63(...);

#pragma code_seg(".text$00583130")
void __fastcall FUN_00583130(int arg1)
{
  if (*(int *)(arg1 + 0x40) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x40));
  }
  if (*(int *)(arg1 + 0x34) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x34));
  }
  if (*(int *)(arg1 + 0x28) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x28));
  }
  if (*(int *)(arg1 + 0x1c) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x1c));
  }
  if (*(int *)(arg1 + 0x10) != 0) {
    FUN_0090cf63(*(int *)(arg1 + 0x10));
  }
  return;
}
#pragma code_seg()
