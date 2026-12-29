//@@block 004C40B0
typedef unsigned int undefined4;
undefined4  FUN_004c40b0_004C40B0(undefined4 arg1);
































































#pragma code_seg(".text$004C40B0")
undefined4  FUN_004c40b0_004C40B0(undefined4 arg1)
{
  switch(arg1) {
  case 2:
  case 3:
  case 8:
  case 10:
  case 0xc:
    return 3;
  case 4:
    return 1;
  case 5:
    return 2;
  case 1:
  case 6:
  case 7:
  case 9:
  case 0xb:
    return 0xffffffff;
  default:
    return 0xffffffff;
  }
}

















