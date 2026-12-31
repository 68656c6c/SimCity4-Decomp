int __fastcall FUN_0057a2f0(int arg1);
int __fastcall FUN_0057c040(int arg1);

#pragma code_seg(".text$0057A2F0")
int __fastcall FUN_0057a2f0(int arg1)
{
  unsigned int *pu1;
  int i2;
  
  i2 = 0;
  for (pu1 = (unsigned int *)**(unsigned int **)(arg1 + 0xd8);
      pu1 != *(unsigned int **)(arg1 + 0xd8); pu1 = (unsigned int *)*pu1) {
    i2 = i2 + 1;
  }
  return i2;
}

#pragma code_seg(".text$0057C040")
int __fastcall FUN_0057c040(int arg1)
{
  if (*(int *)(arg1 + 0xc) != 0) {
    return *(int *)(arg1 + 0xc) + 8;
  }
  return 0;
}
#pragma code_seg()
