typedef unsigned int undefined4;
int __fastcall FUN_006e14b0(int arg1);

#pragma code_seg(".text$006E14B0")
int __fastcall FUN_006e14b0(int arg1)
{
  undefined4 *pu1;
  int i2;
  
  i2 = 0;
  for (pu1 = (undefined4 *)**(undefined4 **)(arg1 + 0xd4);
      pu1 != *(undefined4 **)(arg1 + 0xd4); pu1 = (undefined4 *)*pu1) {
    i2 = i2 + 1;
  }
  return i2;
}
#pragma code_seg()
