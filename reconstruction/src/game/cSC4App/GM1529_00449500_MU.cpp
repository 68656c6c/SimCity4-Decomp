//@@block 00449500
int __stdcall FUN_00449500_00449500(int arg1);








































#pragma code_seg(".text$00449500")
int __stdcall FUN_00449500_00449500(int arg1)
{
  switch(arg1) {
  case 2:
    return 8;
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
    return 0x10;
  case 8:
  case 9:
    return 0x20;
  default:
    return 0;
  }
}

































