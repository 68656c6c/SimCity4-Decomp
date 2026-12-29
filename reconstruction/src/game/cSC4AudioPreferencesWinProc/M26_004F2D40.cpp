typedef unsigned char undefined;
void  FUN_004f2d40();
int FUN_004f2910(...);
int FUN_004f2b70(...);
extern undefined DAT_00b21a38;
extern undefined DAT_00b21a39;

#pragma code_seg(".text$004F2D40")
void  FUN_004f2d40()
{
  if (DAT_00b21a39 == '\0') {
    DAT_00b21a39 = '\x01';
    DAT_00b21a38 = 0;
    FUN_004f2b70();
    FUN_004f2910(0);
    FUN_004f2910(1);
  }
  return;
}
#pragma code_seg()
