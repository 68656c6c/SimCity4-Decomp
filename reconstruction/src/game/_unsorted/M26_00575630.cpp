int __fastcall FUN_00575630(int arg1);

#pragma code_seg(".text$00575630")
int __fastcall FUN_00575630(int arg1)
{
  if (*(int *)(arg1 + 0x10) != 0) {
    return *(int *)(arg1 + 0x10) + 8;
  }
  return 0;
}
#pragma code_seg()
