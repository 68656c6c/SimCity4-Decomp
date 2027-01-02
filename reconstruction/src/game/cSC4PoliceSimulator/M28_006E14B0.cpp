int __fastcall GetJailCount(int arg1);

#pragma code_seg(".text$006E14B0")
int __fastcall GetJailCount(int arg1)
{
  unsigned int *pu1;
  int i2;
  
  i2 = 0;
  for (pu1 = (unsigned int *)**(unsigned int **)(arg1 + 0xd4);
      pu1 != *(unsigned int **)(arg1 + 0xd4); pu1 = (unsigned int *)*pu1) {
    i2 = i2 + 1;
  }
  return i2;
}
#pragma code_seg()
