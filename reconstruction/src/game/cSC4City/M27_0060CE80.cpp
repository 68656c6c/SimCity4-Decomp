typedef unsigned int undefined4;
undefined4 __fastcall FUN_0060ce80(int arg1);
int __fastcall FUN_0060fb50(int arg1);
undefined4 __fastcall FUN_0060fb80(int arg1);
undefined4  FUN_00610530();

#pragma code_seg(".text$0060CE80")
undefined4 __fastcall FUN_0060ce80(int arg1)
{
  return *(undefined4 *)(arg1 + 4);
}

#pragma code_seg(".text$0060FB50")
int __fastcall FUN_0060fb50(int arg1)
{
  return arg1 + 4;
}

#pragma code_seg(".text$0060FB80")
undefined4 __fastcall FUN_0060fb80(int arg1)
{
  return *(undefined4 *)(arg1 + 0x28);
}

#pragma code_seg(".text$00610530")
undefined4  FUN_00610530()
{
  return 0xc990bd46;
}
#pragma code_seg()
