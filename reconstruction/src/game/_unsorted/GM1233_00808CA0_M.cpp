//@@block 00808CA0
bool __fastcall FUN_00808ca0(int *arg1);
int FUN_005e5620(...);











































#pragma code_seg(".text$00808CA0")
bool __fastcall FUN_00808ca0(int *arg1)
{
  if (*arg1 != 0) {
    FUN_005e5620(*arg1);
    *arg1 = 0;
    arg1[1] = 0;
    arg1[2] = 0;
    arg1[3] = -1;
    arg1[4] = 0;
  }
  return 1;
}




























































