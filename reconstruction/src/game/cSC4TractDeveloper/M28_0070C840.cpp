typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void  FUN_0070af20(int arg1);
/* WARNING: Removing unreachable block (ram,0x0070afd0) */ /* WARNING: Removing unreachable block (ram,0x0070afd2) */ /* WARNING: Removing unreachable block (ram,0x0070b050) */ /* WARNING: Removing unreachable block (ram,0x0070b052) */ void __fastcall FUN_0070af60(int arg1);
void  FUN_0070be40(int arg1);
void  FUN_0070c3f0(int arg1);
int __fastcall FUN_0070c840(int arg1);
void  FUN_0070c890();
void  FUN_0070c8a0();
void  FUN_0070c8b0();
void  FUN_0070c8c0();
unsigned int __fastcall GetCurrentStyle_0070C8D0(int arg1);
void __fastcall FUN_0070cac0(int *arg1, int _edx, int *arg2, int arg3, int arg4, int *arg5, int arg6);
void __fastcall FUN_0070cfa0(int arg1);
unsigned int  FUN_0070d780(short arg1, short arg2, short arg3, short arg4);
unsigned int  FUN_0070d7d0();
unsigned int __fastcall QueryInterface_0070D7E0(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall FUN_0070da40(int arg1);
unsigned int __fastcall FUN_0070ddd0(int arg1, int _edx, int arg2, int arg3, int *arg4, int *arg5);
void  SetMaxTripCapacity_0070DF70(unsigned int arg1, unsigned int arg2);
uint  GetMaxTripCapacity_0070DF90(int *arg1);
uint  FUN_0070dff0(int *arg1, int arg2);
uint  FUN_0070e050(int *arg1, int arg2);
bool __fastcall FUN_0070e0b0(int arg1, int _edx, int *arg2);
bool __fastcall FUN_0070e160(int arg1, int _edx, int *arg2);
void  FUN_0070e220();
unsigned int *  FUN_0070e260(unsigned int *arg1, int arg2, unsigned int *arg3);
int __fastcall FUN_0070e2f0(int *arg1);
unsigned char __fastcall FUN_0070e320(int arg1, int _edx, unsigned int arg2);
unsigned int __fastcall FUN_0070e7d0(int arg1);
int __fastcall FUN_0070eab0(int arg1, int _edx, int arg2, uint arg3, int arg4, int arg5, int arg6);
void  FUN_0070ec10(unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
void  FUN_0070eed0(int arg1);
void  FUN_0070ef10(int arg1);
void  FUN_0070ef50(int arg1);
extern unsigned char DAT_00ab31a8;
extern unsigned char DAT_00ab325c;
extern unsigned char DAT_00ab326c;
extern unsigned char DAT_00b0d470;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d08;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b4afcc;
extern unsigned char DAT_00b4afd0;
extern unsigned char DAT_00b4b300;
extern unsigned char DAT_00b4b304;
extern unsigned char DAT_00b4b308;
extern unsigned char PTR_FUN_00a827d8;
extern unsigned char PTR_FUN_00ab30ec;
extern unsigned char PTR_FUN_00ab3104;
extern unsigned char PTR_FUN_00ab3118;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;

void  FUN_0070af20(int arg1);
/* WARNING: Removing unreachable block (ram,0x0070afd0) */ /* WARNING: Removing unreachable block (ram,0x0070afd2) */ /* WARNING: Removing unreachable block (ram,0x0070b050) */ /* WARNING: Removing unreachable block (ram,0x0070b052) */ void __fastcall FUN_0070af60(int arg1);
void  FUN_0070be40(int arg1);
void  FUN_0070c3f0(int arg1);
void  FUN_0070c890();
void  FUN_0070c8a0();
void  FUN_0070c8b0();
void  FUN_0070c8c0();
unsigned int __fastcall GetCurrentStyle_0070C8D0(int arg1);
void __fastcall FUN_0070cac0(int *arg1, int _edx, int *arg2, int arg3, int arg4, int *arg5, int arg6);
void __fastcall FUN_0070cfa0(int arg1);
unsigned int  FUN_0070d780(short arg1, short arg2, short arg3, short arg4);
unsigned int __fastcall QueryInterface_0070D7E0(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall FUN_0070da40(int arg1);
unsigned int __fastcall FUN_0070ddd0(int arg1, int _edx, int arg2, int arg3, int *arg4, int *arg5);
void  SetMaxTripCapacity_0070DF70(unsigned int arg1, unsigned int arg2);
uint  GetMaxTripCapacity_0070DF90(int *arg1);
uint  FUN_0070dff0(int *arg1, int arg2);
uint  FUN_0070e050(int *arg1, int arg2);
bool __fastcall FUN_0070e0b0(int arg1, int _edx, int *arg2);
bool __fastcall FUN_0070e160(int arg1, int _edx, int *arg2);
void  FUN_0070e220();
unsigned int *  FUN_0070e260(unsigned int *arg1, int arg2, unsigned int *arg3);
int __fastcall FUN_0070e2f0(int *arg1);
unsigned char __fastcall FUN_0070e320(int arg1, int _edx, unsigned int arg2);
unsigned int __fastcall FUN_0070e7d0(int arg1);
int __fastcall FUN_0070eab0(int arg1, int _edx, int arg2, uint arg3, int arg4, int arg5, int arg6);
void  FUN_0070ec10(unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
void  FUN_0070eed0(int arg1);
void  FUN_0070ef10(int arg1);
void  FUN_0070ef50(int arg1);

#pragma code_seg(".text$0070C840")
int __fastcall FUN_0070c840(int arg1)
{
  return arg1 + 0x118;
}

class cSC4TractDeveloper_0070C850
{
public:
  bool IsUsingAllStylesAtOnce();
  void UseAllStylesAtOnce(bool useAll);

  char unknown_0x000[0x12c];
  bool unknown_0x12c;
};

#pragma code_seg(".text$0070C850")
bool cSC4TractDeveloper_0070C850::IsUsingAllStylesAtOnce()
{
  return !unknown_0x12c;
}

#pragma code_seg(".text$0070C860")
void cSC4TractDeveloper_0070C850::UseAllStylesAtOnce(bool useAll)
{
  unknown_0x12c = !useAll;
}

#pragma code_seg(".text$0070D7D0")
unsigned int  FUN_0070d7d0()
{
  return 0x6990c1aa;
}
#pragma code_seg()
