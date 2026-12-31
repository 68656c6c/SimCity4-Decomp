typedef unsigned char byte;
unsigned int  FUN_005d6130();
int __fastcall FUN_005d6140(int arg1);
int __fastcall FUN_005d6190(int arg1);
void __fastcall FUN_005d6360(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_005d6380(int arg1, int _edx, unsigned int *arg2);
void  FUN_005d67e0(float *arg1, float *arg2, float *arg3, float *arg4);
double  FUN_005d6890(float *arg1, float *arg2, float *arg3);
void  FUN_005d6f10(float *arg1, float *arg2, float *arg3);
void  FUN_005d6f50(float *arg1, float *arg2, float *arg3);
unsigned int __fastcall FUN_005d9670(int arg1);
unsigned int __fastcall FUN_005d9ee0(unsigned int arg1, int _edx, byte arg2);
unsigned int __fastcall FUN_005d9f80(unsigned int arg1, int _edx, byte arg2);
int FUN_005d9c30(...);
int FUN_005d9d50(...);

#pragma code_seg(".text$005D6130")
unsigned int  FUN_005d6130()
{
  return 0x49c05c8f;
}

#pragma code_seg(".text$005D6140")
int __fastcall FUN_005d6140(int arg1)
{
  return (int)*(char *)(arg1 + 0x58);
}

#pragma code_seg(".text$005D6190")
int __fastcall FUN_005d6190(int arg1)
{
  return (int)*(char *)(arg1 + 0x59);
}

#pragma code_seg(".text$005D6360")
void __fastcall FUN_005d6360(int arg1, int _edx, unsigned int *arg2)
{
  *arg2 = *(unsigned int *)(arg1 + 0x3c);
  arg2[1] = *(unsigned int *)(arg1 + 0x40);
  arg2[2] = *(unsigned int *)(arg1 + 0x44);
  return;
}

#pragma code_seg(".text$005D6380")
void __fastcall FUN_005d6380(int arg1, int _edx, unsigned int *arg2)
{
  *(unsigned int *)(arg1 + 0x3c) = *arg2;
  *(unsigned int *)(arg1 + 0x40) = arg2[1];
  *(unsigned int *)(arg1 + 0x44) = arg2[2];
  return;
}

#pragma code_seg(".text$005D67E0")
void  FUN_005d67e0(float *arg1, float *arg2, float *arg3, float *arg4)
{
  *arg4 = (arg1[2] - arg2[2]) * arg3[1] +
             (arg2[2] - arg3[2]) * arg1[1] + (arg3[2] - arg1[2]) * arg2[1];
  arg4[1] = (*arg1 - *arg2) * arg3[2] +
               (*arg3 - *arg1) * arg2[2] + (*arg2 - *arg3) * arg1[2];
  arg4[2] = (arg2[1] - arg3[1]) * *arg1 +
               (arg3[1] - arg1[1]) * *arg2 + (arg1[1] - arg2[1]) * *arg3;
  arg4[3] = (-((arg2[1] * arg3[2] - arg2[2] * arg3[1]) * *arg1) -
               (arg1[2] * arg3[1] - arg1[1] * arg3[2]) * *arg2) -
               (arg1[1] * arg2[2] - arg1[2] * arg2[1]) * *arg3;
  return;
}

#pragma code_seg(".text$005D6890")
double  FUN_005d6890(float *arg1, float *arg2, float *arg3)
{
  return ((double)*arg1 - (double)*arg2) * (double)arg3[1] -
         ((double)arg1[1] - (double)arg2[1]) * (double)*arg3;
}

#pragma code_seg(".text$005D6F10")
void  FUN_005d6f10(float *arg1, float *arg2, float *arg3)
{
  *arg3 = arg2[2] * arg1[1] - arg1[2] * arg2[1];
  arg3[1] = arg1[2] * *arg2 - *arg1 * arg2[2];
  arg3[2] = *arg1 * arg2[1] - *arg2 * arg1[1];
  return;
}

#pragma code_seg(".text$005D6F50")
void  FUN_005d6f50(float *arg1, float *arg2, float *arg3)
{
  *arg3 = *arg2;
  arg3[1] = arg2[1];
  arg3[2] = arg2[2];
  arg3[3] = -(*arg1 * *arg2 + arg1[2] * arg2[2] + arg1[1] * arg2[1]);
  return;
}

#pragma code_seg(".text$005D9670")
unsigned int __fastcall FUN_005d9670(int arg1)
{
  if ((*(int *)(arg1 + 4) != 0) && (*(int *)(arg1 + 8) != 0)) {
    return 1;
  }
  return 0;
}

#pragma code_seg(".text$005D9EE0")
unsigned int __fastcall FUN_005d9ee0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_005d9c30();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$005D9F80")
unsigned int __fastcall FUN_005d9f80(unsigned int arg1, int _edx, byte arg2)
{
  FUN_005d9d50();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}
#pragma code_seg()
