typedef unsigned int uint;
uint  FUN_0083c490(uint arg1, uint arg2, int arg3);

#pragma code_seg(".text$0083C490")
uint  FUN_0083c490(uint arg1, uint arg2, int arg3)
{
  return ((((arg2 & 0x3e0) - (arg1 & 0x3e0)) * arg3 +
           ((arg1 & 0xffffffe0) + 0x10) * 0x20 & 0x7c00) +
          (((arg2 & 0x7c1f) - (arg1 & 0x7c1f)) * arg3 + 0x4010 +
           (arg1 & 0xfffffc1f) * 0x20 & 0xf83e0) | 0x100000) >> 5;
}
#pragma code_seg()
