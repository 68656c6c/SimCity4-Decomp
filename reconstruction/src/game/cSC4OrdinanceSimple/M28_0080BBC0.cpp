typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int __fastcall FUN_0080bbe0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall FUN_0080bc00(int arg1);
unsigned int  FUN_0080bcb0();
void  FUN_0080bcc0();
void  FUN_0080bcd0();
void  FUN_0080bce0();
void  FUN_0080bcf0();
void  FUN_0080bd00();
void  FUN_0080bd10();
void  FUN_0080bd20();
void  FUN_0080bd30();
void  FUN_0080bd40();
void  FUN_0080bd50();
void  FUN_0080bd60();
unsigned int  FUN_0080bdb0();
unsigned int  FUN_0080be00();
unsigned int __fastcall FUN_0080be50(unsigned int arg1, int _edx, byte arg2);
unsigned int  FUN_0080be80();
unsigned int  FUN_0080bf80();
unsigned int __fastcall FUN_0080c0f0(int *arg1);
unsigned int  FUN_0080c110();
void __fastcall FUN_0080c190(int arg1);
void __fastcall FUN_0080c1d0(int *arg1);
unsigned int __fastcall FUN_0080c320(unsigned int arg1, int _edx, byte arg2);
unsigned int  FUN_0080c340();
unsigned int  FUN_0080c530();
unsigned int  FUN_0080c580();
unsigned int  FUN_0080c650();
unsigned int  FUN_0080c6a0();
unsigned int  FUN_0080c6f0();
unsigned int  FUN_0080c740();
void __fastcall FUN_0080c750(int arg1);
int FUN_0080cd50(...);
int FUN_0080ed70(...);
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d00;
extern unsigned char DAT_00b43d08;
extern unsigned char DAT_00b43d28;
extern unsigned char DAT_00b43d64;
extern unsigned char DAT_00b43d98;
extern unsigned char DAT_00b43da0;
extern unsigned char DAT_00b43db4;
extern unsigned char DAT_00b43dc4;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00abd940;
extern unsigned char PTR_FUN_00abd958;
extern unsigned char PTR_FUN_00abd9bc;
extern unsigned char PTR_FUN_00abd9d8;
extern unsigned char PTR_FUN_00abda60;
extern unsigned char PTR_FUN_00abda78;
extern unsigned char PTR_FUN_00abdadc;
extern unsigned char PTR_FUN_00abdaf8;
extern unsigned char PTR_FUN_00abdb80;
extern unsigned char PTR_FUN_00abdb98;
extern unsigned char PTR_FUN_00abdbfc;
extern unsigned char PTR_FUN_00abdc18;
extern unsigned char PTR_FUN_00abdca0;
extern unsigned char PTR_FUN_00abdcb8;
extern unsigned char PTR_FUN_00abdd1c;
extern unsigned char PTR_FUN_00abdd38;
extern unsigned char PTR_FUN_00abddc0;
extern unsigned char PTR_FUN_00abddd8;
extern unsigned char PTR_FUN_00abde3c;
extern unsigned char PTR_FUN_00abde58;
extern unsigned char PTR_FUN_00abdee0;
extern unsigned char PTR_FUN_00abdef8;
extern unsigned char PTR_FUN_00abdf5c;
extern unsigned char PTR_FUN_00abdf78;
extern unsigned char PTR_FUN_00abe000;
extern unsigned char PTR_FUN_00abe018;
extern unsigned char PTR_FUN_00abe07c;
extern unsigned char PTR_FUN_00abe098;
extern unsigned char PTR_FUN_00abe120;
extern unsigned char PTR_FUN_00abe138;
extern unsigned char PTR_FUN_00abe19c;
extern unsigned char PTR_FUN_00abe1b8;
extern unsigned char PTR_FUN_00abe240;
extern unsigned char PTR_FUN_00abe258;
extern unsigned char PTR_FUN_00abe2bc;
extern unsigned char PTR_FUN_00abe2d8;
extern unsigned char PTR_FUN_00abe360;
extern unsigned char PTR_FUN_00abe378;
extern unsigned char PTR_FUN_00abe3dc;
extern unsigned char PTR_FUN_00abe3f8;
extern unsigned char PTR_FUN_00abe480;
extern unsigned char PTR_FUN_00abe498;
extern unsigned char PTR_FUN_00abe4fc;
extern unsigned char PTR_FUN_00abe518;
extern unsigned char PTR_FUN_00abe5a0;
extern unsigned char PTR_FUN_00abe5b8;
extern unsigned char PTR_FUN_00abe61c;
extern unsigned char PTR_FUN_00abe638;

unsigned int __fastcall FUN_0080bbe0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void  FUN_0080bcc0();
void  FUN_0080bcd0();
void  FUN_0080bce0();
void  FUN_0080bcf0();
void  FUN_0080bd00();
void  FUN_0080bd10();
void  FUN_0080bd20();
void  FUN_0080bd30();
void  FUN_0080bd40();
void  FUN_0080bd50();
void  FUN_0080bd60();
unsigned int __fastcall FUN_0080c0f0(int *arg1);
void __fastcall FUN_0080c190(int arg1);
void __fastcall FUN_0080c1d0(int *arg1);
void __fastcall FUN_0080c750(int arg1);

class cSC4OrdinanceSimple_0080BBC0
{
public:
  bool ForceAvailable(bool isAvailable);
  bool ForceOn(bool isOn);
  void *GetName();
  void *GetChanceAvailability();
  __int64 GetEnactmentIncome();
  __int64 GetRetracmentIncome();
  float GetMonthlyIncomeFactor();
  bool IsAvailable();
  int IsOn();
  bool IsEnabled();

  char unknown_0x00[0x3c];
  unsigned int name;
  char unknown_0x40[0x28];
  unsigned int chanceAvailability;
  char unknown_0x6c[0x4];
  __int64 enactmentIncome;
  __int64 retracementIncome;
  char unknown_0x80[0x8];
  float monthlyIncomeFactor;
  char unknown_0x8c[0x5];
  bool available;
  bool on;
  bool enabled;
};

#pragma code_seg(".text$0080BBC0")
bool cSC4OrdinanceSimple_0080BBC0::ForceAvailable(bool isAvailable)
{
  available = isAvailable;
  return true;
}

#pragma code_seg(".text$0080BBD0")
bool cSC4OrdinanceSimple_0080BBC0::ForceOn(bool isOn)
{
  on = isOn;
  return true;
}

#pragma code_seg(".text$0080BC00")
unsigned int __fastcall FUN_0080bc00(int arg1)
{
  return *(unsigned int *)(arg1 + 0x38);
}

#pragma code_seg(".text$0080BC10")
void *cSC4OrdinanceSimple_0080BBC0::GetName()
{
  return &name;
}

#pragma code_seg(".text$0080BC20")
void *cSC4OrdinanceSimple_0080BBC0::GetChanceAvailability()
{
  return &chanceAvailability;
}

#pragma code_seg(".text$0080BC30")
__int64 cSC4OrdinanceSimple_0080BBC0::GetEnactmentIncome()
{
  return enactmentIncome;
}

#pragma code_seg(".text$0080BC40")
__int64 cSC4OrdinanceSimple_0080BBC0::GetRetracmentIncome()
{
  return retracementIncome;
}

#pragma code_seg(".text$0080BC50")
float cSC4OrdinanceSimple_0080BBC0::GetMonthlyIncomeFactor()
{
  return monthlyIncomeFactor;
}

#pragma code_seg(".text$0080BC60")
bool cSC4OrdinanceSimple_0080BBC0::IsAvailable()
{
  return available;
}

#pragma code_seg(".text$0080BC70")
int cSC4OrdinanceSimple_0080BBC0::IsOn()
{
  if ((available) && (on)) {
    return 1;
  }
  return 0;
}

#pragma code_seg(".text$0080BC90")
bool cSC4OrdinanceSimple_0080BBC0::IsEnabled()
{
  return enabled;
}

#pragma code_seg(".text$0080BCB0")
unsigned int  FUN_0080bcb0()
{
  return 0xa2bf1ddc;
}

#pragma code_seg(".text$0080BDB0")
unsigned int  FUN_0080bdb0()
{
  return 0xa2bf1e43;
}

#pragma code_seg(".text$0080BE00")
unsigned int  FUN_0080be00()
{
  return 0xd0723d;
}

#pragma code_seg(".text$0080BE50")
unsigned int __fastcall FUN_0080be50(unsigned int arg1, int _edx, byte arg2)
{
  FUN_0080cd50();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0080BE80")
unsigned int  FUN_0080be80()
{
  return 0x40d07236;
}

#pragma code_seg(".text$0080BF80")
unsigned int  FUN_0080bf80()
{
  return 0x815b4cef;
}

#pragma code_seg(".text$0080C110")
unsigned int  FUN_0080c110()
{
  return 0x22f6e80c;
}

#pragma code_seg(".text$0080C320")
unsigned int __fastcall FUN_0080c320(unsigned int arg1, int _edx, byte arg2)
{
  FUN_0080ed70();
  if ((arg2 & 1) != 0) {
    operator delete((void *)arg1);
  }
  return arg1;
}

#pragma code_seg(".text$0080C340")
unsigned int  FUN_0080c340()
{
  return 0xa0d07129;
}

#pragma code_seg(".text$0080C530")
unsigned int  FUN_0080c530()
{
  return 0x62bf1daa;
}

#pragma code_seg(".text$0080C580")
unsigned int  FUN_0080c580()
{
  return 0x62bf1db9;
}

#pragma code_seg(".text$0080C650")
unsigned int  FUN_0080c650()
{
  return 0xe0d0722e;
}

#pragma code_seg(".text$0080C6A0")
unsigned int  FUN_0080c6a0()
{
  return 0x22f6e81b;
}

#pragma code_seg(".text$0080C6F0")
unsigned int  FUN_0080c6f0()
{
  return 0x82b9999b;
}

#pragma code_seg(".text$0080C740")
unsigned int  FUN_0080c740()
{
  return 0xe0d07233;
}
#pragma code_seg()
