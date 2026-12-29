void __stdcall FUN_0049df00(int *arg1, int *arg2, int *arg3, int *arg4);

#pragma code_seg(".text$0049DF00")
void __stdcall FUN_0049df00(int *arg1, int *arg2, int *arg3, int *arg4)
{
  if (*arg1 < 0) {
    *arg1 = 0;
  }
  if (*arg2 < 0) {
    *arg2 = 0;
  }
  if (*arg1 >= 0xc0) {
    *arg1 = 0xbf;
  }
  if (*arg2 >= 0xc0) {
    *arg2 = 0xbf;
  }
  if (*arg3 < 0) {
    *arg3 = 0;
  }
  if (*arg4 < 0) {
    *arg4 = 0;
  }
  if (*arg3 >= 0xc0) {
    *arg3 = 0xbf;
  }
  if (*arg4 >= 0xc0) {
    *arg4 = 0xbf;
  }
  return;
}



