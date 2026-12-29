typedef unsigned int undefined4;
void __fastcall FUN_004f7bd0(int arg1, int _edx, undefined4 arg2, char arg3);
void __fastcall FUN_004f8030(int arg1, int _edx, undefined4 *arg2);
void __fastcall FUN_004f8240(undefined4 *arg1, int _edx, undefined4 *arg2, char arg3);
void __fastcall FUN_004f8280(int arg1, int _edx, undefined4 *arg2);

#pragma code_seg(".text$004F7BD0")
void __fastcall FUN_004f7bd0(int arg1, int _edx, undefined4 arg2, char arg3)
{
  *(undefined4 *)(arg1 + 0x18) = arg2;
  if ((arg3 != '\0') || (*(char *)(arg1 + 0x38) == '\0')) {
    *(undefined4 *)(arg1 + 0x1c) = arg2;
  }
  return;
}

#pragma code_seg(".text$004F8030")
void __fastcall FUN_004f8030(int arg1, int _edx, undefined4 *arg2)
{
  if ((int *)**(int **)(arg1 + 0x4c) == *(int **)(arg1 + 0x4c)) {
    *arg2 = *(undefined4 *)(arg1 + 0x20);
    arg2[1] = *(undefined4 *)(arg1 + 0x24);
    arg2[2] = *(undefined4 *)(arg1 + 0x28);
    return;
  }
  *arg2 = *(undefined4 *)(arg1 + 0x54);
  arg2[1] = *(undefined4 *)(arg1 + 0x58);
  arg2[2] = *(undefined4 *)(arg1 + 0x5c);
  return;
}

#pragma code_seg(".text$004F8240")
void __fastcall FUN_004f8240(undefined4 *arg1, int _edx, undefined4 *arg2, char arg3)
{
  *arg1 = *arg2;
  arg1[1] = arg2[1];
  arg1[2] = arg2[2];
  if ((arg3 != '\0') || (*(char *)(arg1 + 0xe) == '\0')) {
    arg1[3] = *arg2;
    arg1[4] = arg2[1];
    arg1[5] = arg2[2];
  }
  return;
}

#pragma code_seg(".text$004F8280")
void __fastcall FUN_004f8280(int arg1, int _edx, undefined4 *arg2)
{
  *arg2 = *(undefined4 *)(arg1 + 0xc);
  arg2[1] = *(undefined4 *)(arg1 + 0x10);
  arg2[2] = *(undefined4 *)(arg1 + 0x14);
  return;
}
#pragma code_seg()
