bool __fastcall FUN_00808ca0(int *arg1);











































#pragma code_seg(".text$00808CA0")
bool __fastcall FUN_00808ca0(int *arg1)
{
  if (*arg1 != 0) {
    operator delete((void *)*arg1);
    *arg1 = 0;
    arg1[1] = 0;
    arg1[2] = 0;
    arg1[3] = -1;
    arg1[4] = 0;
  }
  return 1;
}




























































