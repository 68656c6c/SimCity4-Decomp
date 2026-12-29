//@@block 006D5DF0
typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned char undefined; typedef unsigned char undefined1;
void  FUN_006d5df0(int arg1, undefined1 *arg2, ushort *arg3, ushort *arg4);
extern undefined DAT_00ab20d8;
extern undefined DAT_00ab20e8;




















































#pragma code_seg(".text$006D5DF0")
void  FUN_006d5df0(int arg1, undefined1 *arg2, ushort *arg3, ushort *arg4)
{
  byte b1;
  
  *arg2 = (char)((uint)arg1 >> 0x10);
  *arg3 = (ushort)(((uint)arg1 & 0xff00) >> 8);
  *arg4 = (ushort)arg1 & 0xff;
  if (arg1 & 0x80000000) {
    b1 = (byte)((uint)arg1 >> 0x18) & 3;
    *arg3 = *arg3 + *(short *)((int *)&DAT_00ab20d8 + b1);
    *arg4 = *arg4 + *(short *)((int *)&DAT_00ab20e8 + b1);
  }
  return;
}



























































































