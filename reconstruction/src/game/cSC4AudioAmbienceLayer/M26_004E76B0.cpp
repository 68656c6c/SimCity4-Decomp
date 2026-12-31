typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FUN_004e6210(int arg1, int _edx, unsigned char arg2);
unsigned int __fastcall FUN_004e6240(int arg1, int _edx, int arg2);
void __fastcall FUN_004e6300(int *arg1);
unsigned int __fastcall RemoveFreshnessScore_004E6840(int arg1, int _edx, int arg2);
/* WARNING: Removing unreachable block (ram,0x004e6b63) */ /* WARNING: Removing unreachable block (ram,0x004e6ae3) */ /* WARNING: Removing unreachable block (ram,0x004e6be9) */ void __fastcall FUN_004e6a70(int arg1);
void __fastcall FUN_004e7660(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_004e78e0(int arg1);
int __fastcall FUN_004e7a60(int arg1);
int __fastcall FUN_004e82b0(int *arg1);
unsigned int  FUN_004e8300(uint arg1);
int *  FUN_004e8490();
unsigned int __fastcall FUN_004e8c70(int arg1, int _edx, int *arg2);
void __fastcall FUN_004e8d40(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_004e8e10(int arg1, int _edx, int *arg2);
void __fastcall FUN_004e9490(int arg1, int _edx, int *arg2);
unsigned char __fastcall FUN_004e94e0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_004e9d60(int *arg1);
unsigned int __fastcall FUN_004ea080(int arg1, int _edx, int arg2, unsigned int arg3);
int  FUN_004ea100(unsigned int *arg1);
unsigned int __fastcall FUN_004ea150(int arg1);
unsigned int  FUN_004eaaa0(int arg1, int *arg2);
void __fastcall FUN_004eaae0(int arg1);
extern unsigned char DAT_00b2194c;
extern unsigned char DAT_00b21950;
extern unsigned char DAT_00b21954;
extern unsigned char DAT_00b21974;
extern unsigned char DAT_00b43c94;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d0c;
extern unsigned char DAT_00b628ac;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a8eda4;
extern unsigned char PTR_FUN_00a8edbc;
extern unsigned char PTR_FUN_00a934a8;
extern unsigned char PTR_FUN_00a93640;
extern unsigned char PTR_FUN_00a93758;
extern unsigned char PTR_FUN_00a93768;
extern unsigned char PTR_FUN_00a9377c;
extern unsigned char PTR_FUN_00a9378c;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a931c4;
extern unsigned char PTR_PTR_00a9368c;

void __fastcall FUN_004e6210(int arg1, int _edx, unsigned char arg2);
unsigned int __fastcall FUN_004e6240(int arg1, int _edx, int arg2);
void __fastcall FUN_004e6300(int *arg1);
unsigned int __fastcall RemoveFreshnessScore_004E6840(int arg1, int _edx, int arg2);
/* WARNING: Removing unreachable block (ram,0x004e6b63) */ /* WARNING: Removing unreachable block (ram,0x004e6ae3) */ /* WARNING: Removing unreachable block (ram,0x004e6be9) */ void __fastcall FUN_004e6a70(int arg1);
void __fastcall FUN_004e7660(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_004e78e0(int arg1);
int __fastcall FUN_004e7a60(int arg1);
int __fastcall FUN_004e82b0(int *arg1);
unsigned int  FUN_004e8300(uint arg1);
int *  FUN_004e8490();
unsigned int __fastcall FUN_004e8c70(int arg1, int _edx, int *arg2);
void __fastcall FUN_004e8d40(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_004e8e10(int arg1, int _edx, int *arg2);
void __fastcall FUN_004e9490(int arg1, int _edx, int *arg2);
unsigned char __fastcall FUN_004e94e0(int arg1, int _edx, unsigned int arg2);
void __fastcall FUN_004e9d60(int *arg1);
unsigned int __fastcall FUN_004ea080(int arg1, int _edx, int arg2, unsigned int arg3);
int  FUN_004ea100(unsigned int *arg1);
unsigned int __fastcall FUN_004ea150(int arg1);
unsigned int  FUN_004eaaa0(int arg1, int *arg2);
void __fastcall FUN_004eaae0(int arg1);

class cSC4AudioAmbienceLayer_004E76B0
{
public:
  void GetAveragePosition(float *position);

  char unknown_0x00[0xc8];
  float averagePosition[3];
};

#pragma code_seg(".text$004E76B0")
void cSC4AudioAmbienceLayer_004E76B0::GetAveragePosition(float *position)
{
  position[0] = averagePosition[0];
  position[1] = averagePosition[1];
  position[2] = averagePosition[2];
}
#pragma code_seg()
