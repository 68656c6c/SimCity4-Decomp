typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void  FUN_006f2270(int arg1, int arg2, unsigned int arg3);
int  FUN_006f22a0(int arg1, int arg2, unsigned int arg3);
void __fastcall FUN_006f28f0(int arg1, int _edx, int *arg2);
void __fastcall FUN_006f2970(int arg1);
unsigned int __fastcall FUN_006f2a20(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall ToggleSignsAndLabels_006F2BF0(int *arg1);
void  FUN_006f2c20();
void  FUN_006f2c30();
void  FUN_006f2c40();
void  FUN_006f2c50();
void  UpdateAllOptionalProps_006F4DB0();
void __fastcall FUN_006f4e10(int arg1);
void  FUN_006f56a0(int arg1, float arg2);
void  FUN_006f56e0();
unsigned int __fastcall FUN_006f56f0(int arg1);
bool __fastcall Write_006F5850(int arg1, int _edx, int *arg2);
int __fastcall GetMaxPossibleDispatchCount_006F5B00(int *arg1);
int * __fastcall FUN_006f5b40(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int *arg4);
void __fastcall FUN_006f5e40(int arg1, int _edx, int arg2, int arg3, int *arg4, int *arg5);
void __fastcall FUN_006f5eb0(int arg1, int _edx, int arg2, int arg3, int arg4, int *arg5, int *arg6);
bool __fastcall FUN_006f6a50(int arg1, int _edx, unsigned int arg2);
unsigned int  FUN_006f6e50();
unsigned int __fastcall QueryInterface_006F6E60(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall FUN_006f6ee0(int arg1);
uint  FUN_006f6f30(int *arg1);
unsigned int __fastcall FUN_006f6f90(int arg1, int _edx, int arg2);
void __fastcall FUN_006f72c0(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4);
void __fastcall FUN_006f7300(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4);
void __fastcall FUN_006f7340(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4);
void __fastcall GetCellEQ_006F79C0(int arg1, int _edx, uint arg2, uint arg3);
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43cf4;
extern unsigned char DAT_00b43d04;
extern unsigned char DAT_00b43d08;
extern unsigned char DAT_00b4af88;
extern unsigned char PTR_FUN_00ab29d0;
extern unsigned char PTR_FUN_00ab29e8;
extern unsigned char PTR_FUN_00ab29f8;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00ab0fb0;
extern unsigned char PTR_PTR_00ab2ac4;
extern unsigned char PTR_PTR_00ab2adc;
extern unsigned char PTR_PTR_00ab2b10;

void  FUN_006f2270(int arg1, int arg2, unsigned int arg3);
int  FUN_006f22a0(int arg1, int arg2, unsigned int arg3);
void __fastcall FUN_006f28f0(int arg1, int _edx, int *arg2);
void __fastcall FUN_006f2970(int arg1);
unsigned int __fastcall FUN_006f2a20(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall ToggleSignsAndLabels_006F2BF0(int *arg1);
void  FUN_006f2c20();
void  FUN_006f2c30();
void  FUN_006f2c40();
void  FUN_006f2c50();
void  UpdateAllOptionalProps_006F4DB0();
void __fastcall FUN_006f4e10(int arg1);
void  FUN_006f56a0(int arg1, float arg2);
void  FUN_006f56e0();
unsigned int __fastcall FUN_006f56f0(int arg1);
bool __fastcall Write_006F5850(int arg1, int _edx, int *arg2);
int __fastcall GetMaxPossibleDispatchCount_006F5B00(int *arg1);
int * __fastcall FUN_006f5b40(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int *arg4);
void __fastcall FUN_006f5e40(int arg1, int _edx, int arg2, int arg3, int *arg4, int *arg5);
void __fastcall FUN_006f5eb0(int arg1, int _edx, int arg2, int arg3, int arg4, int *arg5, int *arg6);
bool __fastcall FUN_006f6a50(int arg1, int _edx, unsigned int arg2);
unsigned int __fastcall QueryInterface_006F6E60(int *arg1, int _edx, uint arg2, int *arg3);
uint  FUN_006f6f30(int *arg1);
unsigned int __fastcall FUN_006f6f90(int arg1, int _edx, int arg2);
void __fastcall FUN_006f72c0(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4);
void __fastcall FUN_006f7300(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4);
void __fastcall FUN_006f7340(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4);
void __fastcall GetCellEQ_006F79C0(int arg1, int _edx, uint arg2, uint arg3);

class cSC4PropDeveloper_006F2C10
{
public:
  bool AreSignsAndLabelsVisible();

  char unknown_0x000[0xa68];
  bool signsAndLabelsVisible;
};

#pragma code_seg(".text$006F2C10")
bool cSC4PropDeveloper_006F2C10::AreSignsAndLabelsVisible()
{
  return signsAndLabelsVisible;
}

#pragma code_seg(".text$006F6E50")
unsigned int  FUN_006f6e50()
{
  return 0x4990c013;
}

#pragma code_seg(".text$006F6EE0")
void __fastcall FUN_006f6ee0(int arg1)
{
  unsigned int *pu1;
  int i2;
  
  pu1 = (unsigned int *)(arg1 + 0x214);
  i2 = 0x14;
  do {
    pu1[-0x14] = 0;
    *pu1 = 0;
    pu1 = pu1 + 1;
    i2 = i2 + -1;
  } while (i2 != 0);
  *(unsigned int *)(arg1 + 0x348) = 0;
  *(unsigned int *)(arg1 + 0x34c) = 0;
  *(unsigned int *)(arg1 + 0xa8) = 0;
  return;
}

class cSC4ResidentialSimulator_006F6F70
{
public:
  uint GetPopulation();

  char unknown_0x00[0xa4];
  uint population;
};

#pragma code_seg(".text$006F6F70")
uint cSC4ResidentialSimulator_006F6F70::GetPopulation()
{
  return population;
}
#pragma code_seg()
