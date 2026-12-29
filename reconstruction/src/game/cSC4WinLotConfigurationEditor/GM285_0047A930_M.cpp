typedef unsigned char undefined1;
typedef unsigned int undefined4;
void __stdcall FUN_0047a930(undefined1 *arg1, undefined1 *arg2, undefined1 *arg3, undefined1 *arg4, undefined4 *arg5);


#pragma code_seg(".text$0047A930")
void __stdcall FUN_0047a930(undefined1 *arg1, undefined1 *arg2, undefined1 *arg3, undefined1 *arg4, undefined4 *arg5)
{
  *arg5 = 0x3f000000;
  switch(*arg1) {
  case 0:
    *arg2 = 0;
    *arg3 = 0;
    *arg4 = 0x80;
    return;
  case 1:
    *arg2 = 0x80;
    *arg3 = 0;
    *arg4 = 0x80;
    return;
  case 2:
    *arg2 = 0;
    *arg3 = 0x80;
    *arg4 = 0x80;
    return;
  case 3:
    *arg2 = 0;
    *arg3 = 0x48;
    *arg4 = 0x48;
    return;
  case 4:
    *arg2 = 0;
    *arg3 = 0x80;
    *arg4 = 0;
    return;
  default:
    *arg2 = 0x80;
    *arg3 = 0x80;
    *arg4 = 0x80;
    return;
  }
}



