typedef unsigned char byte;
unsigned int __fastcall FUN_0077e420(unsigned int arg1, int _edx, byte arg2);
unsigned char  FUN_0078c760();
int FUN_0077c4c0(...);
extern unsigned char DAT_00b4dfd0;

#pragma code_seg(".text$0077E420")
unsigned int __fastcall FUN_0077e420(unsigned int arg1, int _edx, byte arg2)
{
  FUN_0077c4c0();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0078C760")
unsigned char  FUN_0078c760()
{
  return DAT_00b4dfd0;
}
#pragma code_seg()
