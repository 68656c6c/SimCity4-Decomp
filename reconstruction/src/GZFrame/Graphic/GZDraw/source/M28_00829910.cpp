typedef unsigned char byte;
unsigned int  FUN_00829910();
unsigned int __fastcall FUN_00829ff0(unsigned int arg1, int _edx, byte arg2);
void __fastcall SetGlyphCacheDimensionsHint(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int  FUN_0082abd0();
int FUN_00829db0(...);
int FUN_0082a010(...);

#pragma code_seg(".text$00829910")
unsigned int  FUN_00829910()
{
  return 0x8b3255f9;
}

#pragma code_seg(".text$00829FF0")
unsigned int __fastcall FUN_00829ff0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00829db0();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0082A2D0")
void __fastcall SetGlyphCacheDimensionsHint(int arg1, int _edx, unsigned int arg2, unsigned int arg3)
{
  *(unsigned int *)(arg1 + 8) = arg2;
  *(unsigned int *)(arg1 + 0xc) = arg3;
  FUN_0082a010();
  return;
}

#pragma code_seg(".text$0082ABD0")
unsigned int  FUN_0082abd0()
{
  return 0xab300b20;
}
#pragma code_seg()
