unsigned int __fastcall FUN_0054d3c0(int arg1, int _edx, unsigned int arg2);

#pragma code_seg(".text$0054D3C0")
unsigned int __fastcall FUN_0054d3c0(int arg1, int _edx, unsigned int arg2)
{
  unsigned int u1;
  
  u1 = *(unsigned int *)(arg1 + 0xa8c);
  switch(arg2) {
  case 4:
  case 5:
    return 3;
  case 6:
    return 4;
  case 9:
    return 6;
  case 10:
    u1 = 7;
  }
  return u1;
}
#pragma code_seg()
