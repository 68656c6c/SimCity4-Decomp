typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int __fastcall FUN_005d1db0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1df0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1e30(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1e70(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1eb0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1ef0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_005d1f30(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_005d1f70(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1fb0(int arg1, int _edx, unsigned long long arg2);
void __fastcall FUN_005d1ff0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d2030(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall FUN_005d2070(int arg1);
void __fastcall FUN_005d20c0(int arg1);
unsigned int __fastcall FUN_005d2110(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
bool __fastcall FUN_005d2170(int *arg1);
unsigned int __fastcall FUN_005d25f0(int arg1);
unsigned int __fastcall FUN_005d26c0(int *arg1, int _edx, int *arg2, int arg3);
unsigned char __fastcall FUN_005d2740(unsigned int arg1, int _edx, unsigned int arg2, unsigned int *arg3);
unsigned char __fastcall FUN_005d27e0(unsigned int arg1, int _edx, unsigned int arg2, unsigned int *arg3, unsigned int arg4);
void  FUN_005d2880(int arg1);
void __fastcall FUN_005d28c0(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
int * __fastcall FUN_005d2a60(int *arg1, int _edx, int *arg2, int arg3, uint *arg4);
void  FUN_005d2fe0(int arg1);
unsigned char __fastcall FUN_005d3500(int *arg1);
unsigned int * __fastcall FUN_005d4920(unsigned int *arg1);
unsigned int  FUN_005d4ab0();
double __fastcall FUN_005d4ac0(int arg1);
double __fastcall GetTaxModifier(int arg1);
int __fastcall GetDemandCap(int arg1);
unsigned int __fastcall SimulationBegin_005D4B90(int *arg1);
void __fastcall FUN_005d4cc0(int arg1, int _edx, float arg2);
unsigned char __fastcall EndOfCycle_005D4CF0(int *arg1);
int __fastcall FUN_005d4d90(int *arg1);
void __fastcall CalculateActiveDemand_005D4E60(int arg1, int _edx, char arg2);
char __fastcall FUN_005d5080(int arg1, int _edx, int *arg2);
void __fastcall FUN_005d5360(int arg1, int _edx, int arg2, unsigned int *arg3);
void __fastcall FUN_005d53b0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void  FUN_005d53d0();
void  FUN_005d5500();
void __fastcall FUN_005d5530(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_005d5570(int arg1, int _edx, uint *arg2);
void __fastcall FUN_005d55c0(int arg1, int _edx, char arg2, char arg3, int *arg4);
void __fastcall FUN_005d5a60(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_005d5c70(int arg1, int _edx, int arg2, int *arg3);
extern unsigned char DAT_00aa2868;
extern unsigned char DAT_00b0a828;
extern unsigned char DAT_00b23018;
extern unsigned char DAT_00b2301c;
extern unsigned char DAT_00b23020;
extern unsigned char DAT_00b2302c;
extern unsigned char DAT_00b23030;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cf4;
extern unsigned char DAT_00b43dd0;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00aa2280;
extern unsigned char PTR_FUN_00aa22f4;
extern unsigned char PTR_FUN_00aa2310;
extern unsigned char PTR_FUN_00aa2384;
extern unsigned char PTR_FUN_00aa24f0;
extern unsigned char PTR_FUN_00aa2598;
extern unsigned char PTR_FUN_00aa2654;
extern unsigned char PTR_FUN_00aa268c;
extern unsigned char PTR_FUN_00aa26b4;
extern unsigned char PTR_FUN_00aa273c;
extern unsigned char PTR_FUN_00aa2758;
extern unsigned char PTR_FUN_00aa2808;
extern unsigned char PTR_FUN_00aa2854;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00aa1f38;
extern unsigned char PTR_PTR_00aa239c;
extern unsigned char PTR_PTR_00aa23d4;
extern unsigned char PTR_PTR_00aa2400;
extern unsigned char PTR_PTR_00aa2478;

unsigned int __fastcall FUN_005d1db0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1df0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1e30(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1e70(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1eb0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1ef0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_005d1f30(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_005d1f70(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d1fb0(int arg1, int _edx, unsigned long long arg2);
void __fastcall FUN_005d1ff0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_005d2030(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_005d20c0(int arg1);
unsigned int __fastcall FUN_005d2110(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
bool __fastcall FUN_005d2170(int *arg1);
unsigned int __fastcall FUN_005d26c0(int *arg1, int _edx, int *arg2, int arg3);
unsigned char __fastcall FUN_005d2740(unsigned int arg1, int _edx, unsigned int arg2, unsigned int *arg3);
unsigned char __fastcall FUN_005d27e0(unsigned int arg1, int _edx, unsigned int arg2, unsigned int *arg3, unsigned int arg4);
void  FUN_005d2880(int arg1);
void __fastcall FUN_005d28c0(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
int * __fastcall FUN_005d2a60(int *arg1, int _edx, int *arg2, int arg3, uint *arg4);
void  FUN_005d2fe0(int arg1);
unsigned char __fastcall FUN_005d3500(int *arg1);
unsigned int * __fastcall FUN_005d4920(unsigned int *arg1);
unsigned int __fastcall SimulationBegin_005D4B90(int *arg1);
void __fastcall FUN_005d4cc0(int arg1, int _edx, float arg2);
unsigned char __fastcall EndOfCycle_005D4CF0(int *arg1);
int __fastcall FUN_005d4d90(int *arg1);
void __fastcall CalculateActiveDemand_005D4E60(int arg1, int _edx, char arg2);
char __fastcall FUN_005d5080(int arg1, int _edx, int *arg2);
void __fastcall FUN_005d5360(int arg1, int _edx, int arg2, unsigned int *arg3);
void  FUN_005d53d0();
void  FUN_005d5500();
void __fastcall FUN_005d5570(int arg1, int _edx, uint *arg2);
void __fastcall FUN_005d55c0(int arg1, int _edx, char arg2, char arg3, int *arg4);
void __fastcall FUN_005d5c70(int arg1, int _edx, int arg2, int *arg3);

#pragma code_seg(".text$005D2070")
unsigned int __fastcall FUN_005d2070(int arg1)
{
  return *(unsigned int *)(arg1 + 0x1cc);
}

#pragma code_seg(".text$005D25F0")
unsigned int __fastcall FUN_005d25f0(int arg1)
{
  return *(unsigned int *)(arg1 + 0x1d4);
}

#pragma code_seg(".text$005D4AB0")
unsigned int  FUN_005d4ab0()
{
  return 0x8990c12d;
}

#pragma code_seg(".text$005D4AC0")
double __fastcall FUN_005d4ac0(int arg1)
{
  return (double)*(float *)(arg1 + 0x3c);
}

#pragma code_seg(".text$005D4AD0")
double __fastcall GetTaxModifier(int arg1)
{
  return (double)*(float *)(arg1 + 0x40);
}

#pragma code_seg(".text$005D4AE0")
int __fastcall GetDemandCap(int arg1)
{
  return arg1 + 0x44;
}

class cSC4Demand_005D4C40
{
public:
  float QuerySupplyValue();
  float QueryDemandValue();
  bool AddToSupplyValue(float value);
  bool AddToDemandValue(float value);
  void SetActiveDemandMax(float value);

  char unknown_0x00[0x14];
  float supplyValue;
  float demandValue;
  float addedSupplyValue;
  float addedDemandValue;
  char unknown_0x24[0x8];
  float activeDemandMax;
  float activeDemandMin;
};

#pragma code_seg(".text$005D4C40")
float cSC4Demand_005D4C40::QuerySupplyValue()
{
  return supplyValue;
}

#pragma code_seg(".text$005D4C50")
float cSC4Demand_005D4C40::QueryDemandValue()
{
  return demandValue;
}

#pragma code_seg(".text$005D4C60")
bool cSC4Demand_005D4C40::AddToSupplyValue(float value)
{
  addedSupplyValue += value;
  return true;
}

#pragma code_seg(".text$005D4C70")
bool cSC4Demand_005D4C40::AddToDemandValue(float value)
{
  addedDemandValue += value;
  return true;
}

#pragma code_seg(".text$005D4CA0")
void cSC4Demand_005D4C40::SetActiveDemandMax(float value)
{
  activeDemandMax = value;
  if (value < activeDemandMin) {
    activeDemandMax = activeDemandMin;
  }
}

#pragma code_seg(".text$005D53B0")
void __fastcall FUN_005d53b0(int arg1, int _edx, unsigned int arg2, unsigned int arg3)
{
  *(unsigned int *)(arg1 + 0x58) = arg2;
  *(unsigned int *)(arg1 + 500) = arg3;
  return;
}

#pragma code_seg(".text$005D5530")
void __fastcall FUN_005d5530(int arg1, int _edx, unsigned int *arg2)
{
  arg2[3] = *(unsigned int *)(arg1 + -0x238);
  arg2[4] = *(unsigned int *)(arg1 + -0x234);
  arg2[5] = *(unsigned int *)(arg1 + -0x230);
  *arg2 = *(unsigned int *)(arg1 + -0x244);
  arg2[1] = *(unsigned int *)(arg1 + -0x240);
  arg2[2] = *(unsigned int *)(arg1 + -0x23c);
  return;
}

#pragma code_seg(".text$005D5A60")
void __fastcall FUN_005d5a60(int arg1, int _edx, unsigned int *arg2)
{
  *(unsigned int *)(arg1 + 0x3c) = arg2[3];
  *(unsigned int *)(arg1 + 0x40) = arg2[4];
  *(unsigned int *)(arg1 + 0x44) = arg2[5];
  *(unsigned int *)(arg1 + 0x30) = *arg2;
  *(unsigned int *)(arg1 + 0x34) = arg2[1];
  *(unsigned int *)(arg1 + 0x38) = arg2[2];
  return;
}
#pragma code_seg()
