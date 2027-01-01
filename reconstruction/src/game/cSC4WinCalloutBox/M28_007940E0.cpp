typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int __fastcall FUN_007940e0(unsigned int arg1, int _edx, byte arg2);
int  FUN_007941c0();
void __fastcall FUN_007941f0(int arg1);
unsigned int __fastcall GZOnMouseUpL_00794220(int *arg1);
void __fastcall FUN_00794260(int *arg1, int _edx, unsigned char arg2, unsigned char arg3);
void __fastcall FUN_007942f0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
unsigned int __fastcall FUN_00794360(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned char  FUN_00794390();
unsigned int __fastcall FUN_007943b0(int *arg1);
void  FUN_007945da();
void  FUN_007945e6();
void  FUN_007945f2();
void  FUN_007945fe();
void  FUN_0079460a();
void  FUN_00794616();
void  FUN_00794622();
void  FUN_0079462e();
void __fastcall FUN_00794700(int arg1, int _edx, int *arg2);
unsigned int __fastcall GZOnMouseDownL_00794760(int *arg1, int _edx, int arg2, int arg3);
/* WARNING: Type propagation algorithm not settling */ unsigned int __fastcall FUN_007947d0(int *arg1, int _edx, int arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x00794a75) */ unsigned int __fastcall FUN_00794a20(int arg1);
unsigned int __fastcall Init_00794AA0(int *arg1);
void __fastcall FUN_00795100(int arg1, int _edx, unsigned int arg2, char arg3);
unsigned int  GZCOM_cSC4WinAuraBarCLSID();
void __fastcall FUN_00797c20(int arg1, int _edx, double arg2);
unsigned int __fastcall FUN_00797cc0(int *arg1);
void __fastcall FUN_00797e10(int arg1, int _edx, int *arg2);
int  FUN_00797f20();
void __fastcall FUN_00797f80(int arg1, int _edx, unsigned int arg2);
int __fastcall GetTitle(int arg1);
void __fastcall FUN_00797fe0(int arg1, int _edx, unsigned int arg2);
int __fastcall FUN_00798030(int arg1);
int __fastcall GetAvoidanceRect(int arg1);
int __fastcall GetConstraintRect(int arg1);
unsigned int __fastcall FUN_00798070(int *arg1, int _edx, int *arg2);
void __fastcall FUN_00798090(int *arg1, int _edx, int *arg2, int *arg3);
unsigned int __fastcall FUN_00798220(int arg1);
int FUN_00793f30(...);
extern unsigned char DAT_00a8fa18;
extern unsigned char DAT_00a8fa1c;
extern unsigned char DAT_00ab62b8;
extern unsigned char DAT_00ab62bc;
extern unsigned char DAT_00ab6310;
extern unsigned char DAT_00ab6313;
extern unsigned char DAT_00ab6314;
extern unsigned char DAT_00ab6318;
extern unsigned char DAT_00ab631c;
extern unsigned char DAT_00ab6320;
extern unsigned char DAT_00ab63a4;
extern unsigned char DAT_00ab63a5;
extern unsigned char DAT_00ab63a8;
extern unsigned char DAT_00ab63ab;
extern unsigned char DAT_00b43c94;
extern unsigned char DAT_00b43ce0;
extern unsigned char DAT_00b43dc8;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00ab5da8;
extern unsigned char PTR_FUN_00ab6010;
extern unsigned char PTR_FUN_00ab6488;
extern unsigned char PTR_FUN_00ab64a0;
extern unsigned char PTR_FUN_00ab64b8;
extern unsigned char PTR_PTR_00ab6470;

int  FUN_007941c0();
void __fastcall FUN_007941f0(int arg1);
unsigned int __fastcall GZOnMouseUpL_00794220(int *arg1);
void __fastcall FUN_00794260(int *arg1, int _edx, unsigned char arg2, unsigned char arg3);
void __fastcall FUN_007942f0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4);
unsigned int __fastcall FUN_00794360(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned char  FUN_00794390();
unsigned int __fastcall FUN_007943b0(int *arg1);
void  FUN_007945da();
void  FUN_007945e6();
void  FUN_007945f2();
void  FUN_007945fe();
void  FUN_0079460a();
void  FUN_00794616();
void  FUN_00794622();
void  FUN_0079462e();
void __fastcall FUN_00794700(int arg1, int _edx, int *arg2);
unsigned int __fastcall GZOnMouseDownL_00794760(int *arg1, int _edx, int arg2, int arg3);
/* WARNING: Type propagation algorithm not settling */ unsigned int __fastcall FUN_007947d0(int *arg1, int _edx, int arg2, int arg3);
/* WARNING: Removing unreachable block (ram,0x00794a75) */ unsigned int __fastcall FUN_00794a20(int arg1);
unsigned int __fastcall Init_00794AA0(int *arg1);
void __fastcall FUN_00795100(int arg1, int _edx, unsigned int arg2, char arg3);
void __fastcall FUN_00797c20(int arg1, int _edx, double arg2);
unsigned int __fastcall FUN_00797cc0(int *arg1);
void __fastcall FUN_00797e10(int arg1, int _edx, int *arg2);
int  FUN_00797f20();
void __fastcall FUN_00797f80(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_00797fe0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_00798090(int *arg1, int _edx, int *arg2, int *arg3);
unsigned int __fastcall FUN_00798220(int arg1);

#pragma code_seg(".text$007940E0")
unsigned int __fastcall FUN_007940e0(unsigned int arg1, int _edx, byte arg2)
{
  FUN_00793f30();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$00797BB0")
unsigned int  GZCOM_cSC4WinAuraBarCLSID()
{
  return 0xaa5d16a9;
}

#pragma code_seg(".text$00797FD0")
int __fastcall GetTitle(int arg1)
{
  return arg1 + 0xf4;
}

#pragma code_seg(".text$00798030")
int __fastcall FUN_00798030(int arg1)
{
  return arg1 + 0x108;
}

class cSC4GrowthDeveloper_00798040
{
public:
  void *GetGrowthList();

  char unknown_0x00[0xec];
  unsigned int growthList;
};

#pragma code_seg(".text$00798040")
void *cSC4GrowthDeveloper_00798040::GetGrowthList()
{
  return &growthList;
}

#pragma code_seg(".text$00798050")
int __fastcall GetAvoidanceRect(int arg1)
{
  return arg1 + 0x11c;
}

#pragma code_seg(".text$00798060")
int __fastcall GetConstraintRect(int arg1)
{
  return arg1 + 0xdc;
}

#pragma code_seg(".text$00798070")
unsigned int __fastcall FUN_00798070(int *arg1, int _edx, int *arg2)
{
  if ((*arg1 == *arg2) && (arg1[1] == arg2[1])) {
    return 1;
  }
  return 0;
}
#pragma code_seg()
