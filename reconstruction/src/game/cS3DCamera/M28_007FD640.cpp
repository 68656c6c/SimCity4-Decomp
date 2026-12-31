typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned char __fastcall FUN_007fd0c0(int *arg1, int _edx, int *arg2);
void __fastcall FUN_007fd640(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_007fd680(int arg1, int _edx, float *arg2);
unsigned int __fastcall FUN_007fd710(int arg1, int _edx, unsigned int arg2);
unsigned char  FUN_007fd7d0(int *arg1);
void  FUN_007fd820(unsigned int *arg1);
void  FUN_007fd860();
unsigned int __fastcall FUN_007fda90(int arg1, int _edx, uint arg2);
unsigned int __fastcall FUN_007fdaf0(int arg1, int _edx, uint arg2);
unsigned int __fastcall FUN_007fdb80(int *arg1);
void  FUN_007fdfd0();
void  FUN_007fdfe0();
void  FUN_007fdff0();
void  FUN_007fe000();
void  FUN_007fe010();
void  FUN_007fe020();
void  FUN_007fe030();
void  FUN_007fe040();
void  FUN_007fe050();
void  FUN_007fe060();
void  FUN_007fe070();
void  FUN_007fe080();
void __fastcall FUN_007fe090(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_007fe0f0(int arg1, int _edx, char *arg2);
void __fastcall FUN_007fe190(int arg1, int _edx, int arg2);
void  FUN_007fee10(unsigned int *arg1);
void  FUN_007fee50(unsigned int *arg1);
unsigned int  FUN_007ff010();
int __fastcall FUN_007ff020(int *arg1);
void __fastcall FUN_007ff070(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_007ff080(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
void __fastcall FUN_007ff0b0(int arg1);
int __fastcall FUN_007ff0e0(int arg1);
void __fastcall FUN_007ff0f0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_007ff150(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_007ff190(int arg1);
void __fastcall FUN_007ff230(int arg1, int _edx, unsigned int *arg2);
extern unsigned char DAT_00abd1bc;
extern unsigned char DAT_00abd1c4;
extern unsigned char DAT_00abd27c;
extern unsigned char DAT_00abd284;
extern unsigned char DAT_00b0e340;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b4e65c;
extern unsigned char PTR_FUN_00abd018;
extern unsigned char PTR_FUN_00abd064;
extern unsigned char PTR_FUN_00abd088;
extern unsigned char PTR_FUN_00abd1d0;
extern unsigned char PTR_FUN_00abd21c;
extern unsigned char PTR_FUN_00abd220;
extern unsigned char PTR_FUN_00abd2c4;
extern unsigned char PTR_PTR_00aa1f38;
extern unsigned char PTR_PTR_00abd118;
extern unsigned char PTR_PTR_00abd168;

unsigned char __fastcall FUN_007fd0c0(int *arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_007fd710(int arg1, int _edx, unsigned int arg2);
unsigned char  FUN_007fd7d0(int *arg1);
void  FUN_007fd820(unsigned int *arg1);
void  FUN_007fd860();
unsigned int __fastcall FUN_007fda90(int arg1, int _edx, uint arg2);
unsigned int __fastcall FUN_007fdaf0(int arg1, int _edx, uint arg2);
unsigned int __fastcall FUN_007fdb80(int *arg1);
void  FUN_007fdfd0();
void  FUN_007fdfe0();
void  FUN_007fdff0();
void  FUN_007fe000();
void  FUN_007fe010();
void  FUN_007fe020();
void  FUN_007fe030();
void  FUN_007fe040();
void  FUN_007fe050();
void  FUN_007fe060();
void  FUN_007fe070();
void  FUN_007fe080();
void __fastcall FUN_007fe090(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_007fe0f0(int arg1, int _edx, char *arg2);
void __fastcall FUN_007fe190(int arg1, int _edx, int arg2);
void  FUN_007fee10(unsigned int *arg1);
void  FUN_007fee50(unsigned int *arg1);
int __fastcall FUN_007ff020(int *arg1);
void __fastcall FUN_007ff080(int arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5);
void __fastcall FUN_007ff0b0(int arg1);
void __fastcall FUN_007ff150(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_007ff190(int arg1);

#pragma code_seg(".text$007FD640")
void __fastcall FUN_007fd640(int arg1, int _edx, unsigned int *arg2)
{
  if ((*(int **)(arg1 + -0xac) != (int *)0x0) && (*(int **)(arg1 + -0xdc) != (int *)0x0)) {
    *arg2 = *(unsigned int *)(**(int **)(arg1 + -0xac) + **(int **)(arg1 + -0xdc) * 4);
    return;
  }
  *arg2 = 0;
  return;
}

#pragma code_seg(".text$007FD680")
void __fastcall FUN_007fd680(int arg1, int _edx, float *arg2)
{
  *arg2 = *(float *)(arg1 + -0x110);
  arg2[1] = *(float *)(arg1 + -0x10c);
  arg2[2] = *(float *)(arg1 + -0x108);
  *arg2 = *(float *)(arg1 + -0x100) + *arg2;
  arg2[1] = *(float *)(arg1 + -0xfc) + arg2[1];
  arg2[2] = *(float *)(arg1 + -0xf8) + arg2[2];
  arg2[3] = *(float *)(arg1 + -0x110);
  arg2[4] = *(float *)(arg1 + -0x10c);
  arg2[5] = *(float *)(arg1 + -0x108);
  arg2[3] = *(float *)(arg1 + -0xf4) + arg2[3];
  arg2[4] = *(float *)(arg1 + -0xf0) + arg2[4];
  arg2[5] = *(float *)(arg1 + -0xec) + arg2[5];
  return;
}

#pragma code_seg(".text$007FF010")
unsigned int  FUN_007ff010()
{
  return 0xe9c6262a;
}

#pragma code_seg(".text$007FF070")
void __fastcall FUN_007ff070(int arg1, int _edx, unsigned int arg2)
{
  *(int *)(arg1 + 0x17c) = *(int *)(arg1 + 0x17c) + 1;
  *(unsigned int *)(arg1 + 0x10) = arg2;
  return;
}

#pragma code_seg(".text$007FF0E0")
int __fastcall FUN_007ff0e0(int arg1)
{
  return arg1 + 0x28;
}

#pragma code_seg(".text$007FF0F0")
void __fastcall FUN_007ff0f0(int arg1, int _edx, unsigned int arg2)
{
  *(int *)(arg1 + 0x17c) = *(int *)(arg1 + 0x17c) + 1;
  *(unsigned int *)(arg1 + 0x1a4) = arg2;
  return;
}

class cSC4City_007FF110
{
public:
  void *GetIndustrialSimulator();
  void *GetFloraSimulator();

  char unknown_0x000[0x17c];
  void *floraSimulator;
  void *industrialSimulator;
};

#pragma code_seg(".text$007FF110")
void *cSC4City_007FF110::GetIndustrialSimulator()
{
  return industrialSimulator;
}

#pragma code_seg(".text$007FF120")
void *cSC4City_007FF110::GetFloraSimulator()
{
  return floraSimulator;
}

#pragma code_seg(".text$007FF230")
void __fastcall FUN_007ff230(int arg1, int _edx, unsigned int *arg2)
{
  *arg2 = *(unsigned int *)(arg1 + 0x50);
  arg2[1] = *(unsigned int *)(arg1 + 0x54);
  arg2[2] = *(unsigned int *)(arg1 + 0x58);
  return;
}
#pragma code_seg()
