typedef unsigned int uint;
uint  FUN_008576b0(uint arg1, uint arg2, int arg3);

#pragma code_seg(".text$008576B0")
uint  FUN_008576b0(uint arg1, uint arg2, int arg3)
{
  return ((((arg2 & 0xff00) - (arg1 & 0xff00)) * arg3 +
           ((arg1 & 0xffffff00) + 0x80) * 0x100 ^
          ((arg2 & 0xffff00ff) - (arg1 & 0xff00ff)) * arg3 + -0x7fff80 +
          (arg1 & 0xff) * 0x100) & 0xff0000 ^
         ((arg2 & 0xff00ff) - (arg1 & 0xff00ff)) * arg3 + 0x800080 +
         (arg1 & 0xffff00ff) * 0x100) >> 8 | 0xff000000;
}
#pragma code_seg()
