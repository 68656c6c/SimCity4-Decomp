typedef unsigned int uint;
void  FUN_0053d100(uint arg1, uint *arg2, unsigned char *arg3, unsigned char *arg4, unsigned char *arg5);

#pragma code_seg(".text$0053D100")
void  FUN_0053d100(uint arg1, uint *arg2, unsigned char *arg3, unsigned char *arg4, unsigned char *arg5)
{
  *arg2 = arg1 >> 0x18 & 0xf;
  *arg5 = (char)(arg1 >> 0x10);
  *arg3 = (char)(arg1 >> 8);
  *arg4 = (char)arg1;
  return;
}
#pragma code_seg()
