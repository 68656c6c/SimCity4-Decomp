typedef unsigned int undefined4;
int FUN_00706ea0(...);
int FUN_00707f20(...);
void  FUN_00709520(int arg1, int arg2, undefined4 arg3);

#pragma code_seg(".text$00709520")
void  FUN_00709520(int arg1, int arg2, undefined4 arg3)
{
  int i1;
  int i2;
  
  if (arg1 != arg2) {
    i2 = 0;
    for (i1 = arg2 - arg1 >> 2; i1 != 1; i1 = i1 >> 1) {
      i2 = i2 + 1;
    }
    FUN_00707f20(arg1,arg2,0,i2 * 2,arg3);
    FUN_00706ea0(arg1,arg2,arg3);
  }
  return;
}
#pragma code_seg()
