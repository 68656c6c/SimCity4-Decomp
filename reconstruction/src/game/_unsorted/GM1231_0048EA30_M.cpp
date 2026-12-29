//@@block 0048EA30
typedef unsigned int uint;
int __stdcall FUN_0048ea30(uint arg1);


































#pragma code_seg(".text$0048EA30")
int __stdcall FUN_0048ea30(uint arg1)
{
  int i1;
  uint u2;
  
  if (arg1 != 0) {
    u2 = 1;
    i1 = 0;
    do {
      if ((arg1 & u2) != 0) {
        return i1;
      }
      i1 = i1 + 1;
      u2 = u2 << 1;
    } while (i1 < 4);
  }
  return 4;
}













































