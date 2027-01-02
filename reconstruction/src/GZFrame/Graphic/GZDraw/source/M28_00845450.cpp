typedef unsigned int uint;
uint  FUN_00845450(uint arg1, uint arg2, int arg3);

#pragma code_seg(".text$00845450")
uint  FUN_00845450(uint arg1, uint arg2, int arg3)
{
  return (((arg2 & 0x7e0) - (arg1 & 0x7e0)) * arg3 + ((arg1 & 0xffffffe0) + 0x10) * 0x20
         & 0xfc00) +
         (((arg2 & 0xf81f) - (arg1 & 0xf81f)) * arg3 + 0x8010 +
          (arg1 & 0xfffff81f) * 0x20 & 0x1f03e0) >> 5;
}
#pragma code_seg()
