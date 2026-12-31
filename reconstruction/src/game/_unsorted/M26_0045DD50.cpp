typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int __fastcall FUN_0045dd10(int arg1);
int * __fastcall FUN_0045dd50(int *arg1, int _edx, byte arg2);
void  FUN_0045dd80(int *arg1, int *arg2);
void  FUN_0045ddf0(unsigned int arg1, unsigned int arg2, unsigned int *arg3, unsigned int *arg4);
void  FUN_0045df40(int arg1, int arg2, int arg3, int arg4);
unsigned char __fastcall FUN_0045e0d0(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0045e0f0(int arg1, int _edx, int arg2, int arg3, unsigned char arg4);
int __fastcall FUN_0045e120(int arg1);
void  FUN_0045e230(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045e2e0(int arg1, int _edx, unsigned char arg2);
unsigned int __fastcall FUN_0045e450(int arg1, int _edx, uint arg2, uint arg3);
void  FUN_0045e590(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045e630(int arg1, int _edx, unsigned short arg2);
void __fastcall FUN_0045e7c0(int arg1, int _edx, int arg2, int arg3, float *arg4, float *arg5);
unsigned int __fastcall FUN_0045e7f0(int arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall FUN_0045e820(int arg1, int _edx, int arg2, int arg3, int arg4, int arg5);
void  FUN_0045e910(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045e9b0(int arg1, int _edx, unsigned int arg2);
void  FUN_0045eb10(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045ebb0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_0045ece0(int arg1, int _edx, int arg2, int arg3, float *arg4, float *arg5);
void __fastcall FUN_0045eef0(int arg1, int _edx, int arg2, int arg3, unsigned int arg4, unsigned int arg5);
double __fastcall GetAverageValueInCellRect_0045EF50(int arg1, int _edx, int arg2, int arg3, int arg4, int arg5);
double  FUN_0045f050(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045f0f0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_0045f230(int arg1, int _edx, int arg2, int arg3, unsigned int arg4);
double __fastcall FUN_0045f250(int arg1, int _edx, int arg2, int arg3);
double __fastcall FUN_0045f280(int arg1, int _edx, int arg2, int arg3, int arg4, int arg5);
double  FUN_0045f380(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045f420(int arg1, int _edx, unsigned long long arg2);
double __fastcall FUN_0045f570(int arg1, int _edx, int arg2, int arg3);
void __fastcall FUN_0045f590(int arg1, int _edx, int arg2, int arg3, unsigned long long arg4);
int FUN_0045f9f0(...);
void RZSTLFree(void *block);
extern unsigned char DAT_00b43cd8;
extern unsigned char PTR_FUN_00a878a4;
extern unsigned char PTR_FUN_00a878c0;
extern unsigned char PTR_FUN_00a87934;
extern unsigned char PTR_FUN_00a87950;
extern unsigned char PTR_FUN_00a879c4;
extern unsigned char PTR_FUN_00a879e0;
extern unsigned char PTR_FUN_00a87a54;
extern unsigned char PTR_FUN_00a87a70;
extern unsigned char PTR_PTR_00a80784;

unsigned int __fastcall FUN_0045dd10(int arg1);
void  FUN_0045ddf0(unsigned int arg1, unsigned int arg2, unsigned int *arg3, unsigned int *arg4);
void  FUN_0045df40(int arg1, int arg2, int arg3, int arg4);
void  FUN_0045e230(int arg1, int arg2, int arg3, int arg4);
void  FUN_0045e590(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045e7c0(int arg1, int _edx, int arg2, int arg3, float *arg4, float *arg5);
unsigned int __fastcall FUN_0045e7f0(int arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall FUN_0045e820(int arg1, int _edx, int arg2, int arg3, int arg4, int arg5);
void  FUN_0045e910(int arg1, int arg2, int arg3, int arg4);
void  FUN_0045eb10(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045eef0(int arg1, int _edx, int arg2, int arg3, unsigned int arg4, unsigned int arg5);
double __fastcall GetAverageValueInCellRect_0045EF50(int arg1, int _edx, int arg2, int arg3, int arg4, int arg5);
double  FUN_0045f050(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045f0f0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_0045f230(int arg1, int _edx, int arg2, int arg3, unsigned int arg4);
double __fastcall FUN_0045f250(int arg1, int _edx, int arg2, int arg3);
double __fastcall FUN_0045f280(int arg1, int _edx, int arg2, int arg3, int arg4, int arg5);
double  FUN_0045f380(int arg1, int arg2, int arg3, int arg4);
void __fastcall FUN_0045f420(int arg1, int _edx, unsigned long long arg2);
void __fastcall FUN_0045f590(int arg1, int _edx, int arg2, int arg3, unsigned long long arg4);

#pragma code_seg(".text$0045DD50")
int * __fastcall FUN_0045dd50(int *arg1, int _edx, byte arg2)
{
  if (*arg1 != 0) {
    RZSTLFree((void *)*arg1);
  }
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0045DD80")
void  FUN_0045dd80(int *arg1, int *arg2)
{
  for (; arg1 != arg2; arg1 = arg1 + 3) {
    if (*arg1 != 0) {
      RZSTLFree((void *)*arg1);
    }
  }
  return;
}

#pragma code_seg(".text$0045E0D0")
unsigned char __fastcall FUN_0045e0d0(int arg1, int _edx, int arg2, int arg3)
{
  return *(unsigned char *)(arg3 + *(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc));
}

#pragma code_seg(".text$0045E0F0")
void __fastcall FUN_0045e0f0(int arg1, int _edx, int arg2, int arg3, unsigned char arg4)
{
  *(unsigned char *)(arg3 + *(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc)) = arg4;
  return;
}

#pragma code_seg(".text$0045E120")
int __fastcall FUN_0045e120(int arg1)
{
  int i1;
  
  if (1 < *(int *)(arg1 + 0xc)) {
    i1 = *(int *)(arg1 + 0xc) + -1;
    *(int *)(arg1 + 0xc) = i1;
    return i1;
  }
  FUN_0045f9f0();
  return 0;
}

#pragma code_seg(".text$0045E2E0")
void __fastcall FUN_0045e2e0(int arg1, int _edx, unsigned char arg2)
{
  int i1;
  int i2;
  int i3;
  int i4;
  
  i4 = 0;
  if (0 < *(int *)(arg1 + 0x20)) {
    i2 = *(int *)(arg1 + 0x24);
    i3 = 0;
    do {
      i1 = 0;
      if (0 < i2) {
        do {
          *(unsigned char *)(i1 + *(int *)(i3 + *(int *)(arg1 + 0x38))) = arg2;
          i2 = *(int *)(arg1 + 0x24);
          i1 = i1 + 1;
        } while (i1 < i2);
      }
      i4 = i4 + 1;
      i3 = i3 + 0xc;
    } while (i4 < *(int *)(arg1 + 0x20));
  }
  return;
}

#pragma code_seg(".text$0045E450")
unsigned int __fastcall FUN_0045e450(int arg1, int _edx, uint arg2, uint arg3)
{
  if ((arg2 < *(uint *)(arg1 + 0x20)) && (arg3 < *(uint *)(arg1 + 0x24))) {
    return 1;
  }
  return 0;
}

#pragma code_seg(".text$0045E630")
void __fastcall FUN_0045e630(int arg1, int _edx, unsigned short arg2)
{
  int i1;
  int i2;
  int i3;
  int i4;
  
  i3 = 0;
  if (0 < *(int *)(arg1 + 0x20)) {
    i2 = *(int *)(arg1 + 0x24);
    i4 = 0;
    do {
      i1 = 0;
      if (0 < i2) {
        do {
          *(unsigned short *)(*(int *)(i4 + *(int *)(arg1 + 0x38)) + i1 * 2) = arg2;
          i2 = *(int *)(arg1 + 0x24);
          i1 = i1 + 1;
        } while (i1 < i2);
      }
      i3 = i3 + 1;
      i4 = i4 + 0xc;
    } while (i3 < *(int *)(arg1 + 0x20));
  }
  return;
}

#pragma code_seg(".text$0045E9B0")
void __fastcall FUN_0045e9b0(int arg1, int _edx, unsigned int arg2)
{
  int i1;
  int i2;
  int i3;
  int i4;
  
  i3 = 0;
  if (0 < *(int *)(arg1 + 0x20)) {
    i2 = *(int *)(arg1 + 0x24);
    i4 = 0;
    do {
      i1 = 0;
      if (0 < i2) {
        do {
          *(unsigned int *)(*(int *)(i4 + *(int *)(arg1 + 0x38)) + i1 * 4) = arg2;
          i2 = *(int *)(arg1 + 0x24);
          i1 = i1 + 1;
        } while (i1 < i2);
      }
      i3 = i3 + 1;
      i4 = i4 + 0xc;
    } while (i3 < *(int *)(arg1 + 0x20));
  }
  return;
}

#pragma code_seg(".text$0045EBB0")
void __fastcall FUN_0045ebb0(int arg1, int _edx, unsigned int arg2, unsigned int arg3)
{
  int i1;
  int i2;
  int i3;
  int i4;
  
  i3 = 0;
  if (0 < *(int *)(arg1 + 0x20)) {
    i2 = *(int *)(arg1 + 0x24);
    i4 = 0;
    do {
      i1 = 0;
      if (0 < i2) {
        do {
          i2 = *(int *)(i4 + *(int *)(arg1 + 0x38));
          *(unsigned int *)(i2 + i1 * 8) = arg2;
          *(unsigned int *)(i2 + 4 + i1 * 8) = arg3;
          i2 = *(int *)(arg1 + 0x24);
          i1 = i1 + 1;
        } while (i1 < i2);
      }
      i3 = i3 + 1;
      i4 = i4 + 0xc;
    } while (i3 < *(int *)(arg1 + 0x20));
  }
  return;
}

#pragma code_seg(".text$0045ECE0")
void __fastcall FUN_0045ece0(int arg1, int _edx, int arg2, int arg3, float *arg4, float *arg5)
{
  *arg4 = (float)arg2 * *(float *)(arg1 + 0x28);
  *arg5 = (float)arg3 * *(float *)(arg1 + 0x2c);
  return;
}

class cSC4SimGrid_0045F210
{
public:
  struct Column
  {
    float *cells;
    float *cellsEnd;
    float *cellsLimit;
  };

  double GetTractValue(int x, int z);

  char unknown_0x00[0x38];
  Column *columns;
};

#pragma code_seg(".text$0045F210")
double cSC4SimGrid_0045F210::GetTractValue(int x, int z)
{
  return columns[x].cells[z];
}

#pragma code_seg(".text$0045F570")
double __fastcall FUN_0045f570(int arg1, int _edx, int arg2, int arg3)
{
  return (double)*(double *)(*(int *)(*(int *)(arg1 + 0x38) + arg2 * 0xc) + arg3 * 8);
}
#pragma code_seg()
