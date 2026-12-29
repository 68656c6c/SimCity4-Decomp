int __fastcall FUN_0051c4a0(int arg1);

#pragma code_seg(".text$0051C4A0")
int __fastcall FUN_0051c4a0(int arg1)
{
  int i1;
  
  i1 = 0;
  for (; arg1 != 0; arg1 = *(int *)(arg1 + 0xc)) {
    i1 = i1 + 1;
  }
  return i1;
}
#pragma code_seg()
