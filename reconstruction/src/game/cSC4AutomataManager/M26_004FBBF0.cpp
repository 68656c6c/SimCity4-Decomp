typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int __fastcall FUN_004fb340(int arg1);
void __fastcall FUN_004fb570(int arg1, int _edx, float arg2, unsigned int arg3);
bool __fastcall Write_004FB5B0(int arg1, int _edx, int *arg2);
void __fastcall FUN_004fb6c0(int *arg1, int _edx, int *arg2, uint *arg3);
void __fastcall FUN_004fb780(int *arg1);
unsigned int __fastcall FUN_004fb9f0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_004fbd30(int arg1, int _edx, int arg2, uint arg3, unsigned int *arg4);
unsigned char  FUN_004fc710(int *arg1);
int __fastcall FUN_004fc8e0(int arg1);
unsigned char  FUN_004fc900();
void __fastcall FUN_004fcca0(int *arg1);
void __fastcall FUN_004fcef0(int arg1, int _edx, int arg2);
void __fastcall FUN_004fcfc0(int *arg1, int _edx, int arg2);
bool __fastcall Write_004FD380(int arg1, int _edx, int *arg2);
void __fastcall FUN_004fd600(float *arg1, int _edx, float arg2, float arg3);
void __fastcall FUN_004fdf90(float *arg1, int _edx, float arg2, float arg3);
void __fastcall FUN_004fdff0(int arg1);
extern unsigned char DAT_00b09904;
extern unsigned char DAT_00b09908;
extern unsigned char DAT_00b0990c;
extern unsigned char DAT_00b09a04;
extern unsigned char DAT_00b09a08;
extern unsigned char DAT_00b09a0c;
extern unsigned char DAT_00b21b00;
extern unsigned char DAT_00b21b0c;
extern unsigned char DAT_00b43cf4;
extern unsigned char DAT_00b43d1c;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b43dc4;
extern unsigned char PTR_FUN_00a94818;
extern unsigned char PTR_FUN_00a94828;
extern unsigned char PTR_FUN_00a94840;
extern unsigned char PTR_FUN_00a94850;
extern unsigned char PTR_FUN_00a94a0c;
extern unsigned char PTR_FUN_00a94a1c;
extern unsigned char PTR_FUN_00a94a30;
extern unsigned char PTR_FUN_00a94a94;
extern unsigned char PTR_FUN_00a94ab0;
extern unsigned char PTR_FUN_00a94b38;

unsigned int __fastcall FUN_004fb340(int arg1);
void __fastcall FUN_004fb570(int arg1, int _edx, float arg2, unsigned int arg3);
bool __fastcall Write_004FB5B0(int arg1, int _edx, int *arg2);
void __fastcall FUN_004fb6c0(int *arg1, int _edx, int *arg2, uint *arg3);
void __fastcall FUN_004fb780(int *arg1);
unsigned int __fastcall FUN_004fb9f0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_004fbd30(int arg1, int _edx, int arg2, uint arg3, unsigned int *arg4);
unsigned char  FUN_004fc710(int *arg1);
int __fastcall FUN_004fc8e0(int arg1);
unsigned char  FUN_004fc900();
void __fastcall FUN_004fcca0(int *arg1);
void __fastcall FUN_004fcef0(int arg1, int _edx, int arg2);
void __fastcall FUN_004fcfc0(int *arg1, int _edx, int arg2);
bool __fastcall Write_004FD380(int arg1, int _edx, int *arg2);
void __fastcall FUN_004fd600(float *arg1, int _edx, float arg2, float arg3);
void __fastcall FUN_004fdf90(float *arg1, int _edx, float arg2, float arg3);
void __fastcall FUN_004fdff0(int arg1);

class cSC4AutomataManager_004FBBF0
{
public:
  void Pause();
  void Resume();

  char unknown_0x00[0x4d];
  bool paused;
};

#pragma code_seg(".text$004FBBF0")
void cSC4AutomataManager_004FBBF0::Pause()
{
  paused = true;
}

#pragma code_seg(".text$004FBC00")
void cSC4AutomataManager_004FBBF0::Resume()
{
  paused = false;
}

class cSC4Airplane_004FD2A0
{
public:
  void SetCallNumber(ushort newCallNumber);

  char unknown_0x000[0x330];
  ushort callNumber;
};

#pragma code_seg(".text$004FD2A0")
void cSC4Airplane_004FD2A0::SetCallNumber(ushort newCallNumber)
{
  callNumber = newCallNumber;
}
#pragma code_seg()
