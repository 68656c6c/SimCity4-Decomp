int __fastcall FUN_004ec5b0(int arg1);
int __fastcall FUN_004ec630(int arg1);
int __fastcall FUN_004ec6a0(int arg1);

#pragma code_seg(".text$004EC5B0")
int __fastcall FUN_004ec5b0(int arg1)
{
  int i1;
  
  if (1 < *(int *)(arg1 + 0xc)) {
    i1 = *(int *)(arg1 + 0xc) + -1;
    *(int *)(arg1 + 0xc) = i1;
    return i1;
  }
  operator delete((void *)arg1);
  return 0;
}

#pragma code_seg(".text$004EC630")
int __fastcall FUN_004ec630(int arg1)
{
  int i1;
  
  if (1 < *(int *)(arg1 + 0x10)) {
    i1 = *(int *)(arg1 + 0x10) + -1;
    *(int *)(arg1 + 0x10) = i1;
    return i1;
  }
  operator delete((void *)arg1);
  return 0;
}

#pragma code_seg(".text$004EC6A0")
int __fastcall FUN_004ec6a0(int arg1)
{
  int i1;
  
  if (1 < *(int *)(arg1 + 4)) {
    i1 = *(int *)(arg1 + 4) + -1;
    *(int *)(arg1 + 4) = i1;
    return i1;
  }
  operator delete((void *)arg1);
  return 0;
}
#pragma code_seg()
