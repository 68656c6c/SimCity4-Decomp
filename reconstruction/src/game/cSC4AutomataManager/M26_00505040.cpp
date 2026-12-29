typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4; typedef unsigned long long undefined8; typedef unsigned long long ulonglong; typedef long long longlong;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10;
int FUN_005000b0(...);
int FUN_005004a0(...);
int FUN_00500680(...);
int FUN_00500980(...);
int FUN_00502850(...);
int FUN_00504be0(...);
void  Write_00504BF0(int *arg1);
void __fastcall FUN_00504c40(int *arg1);
void  FUN_00504c70(int *arg1, undefined4 arg2, int *arg3, int arg4, int *arg5);
void  FUN_00504cb0(int *arg1, undefined4 arg2, int *arg3, int arg4, int *arg5);
int FUN_00504cf0(...);
int FUN_00504d90(...);
int FUN_00504e30(...);
int FUN_00504e70(...);
int FUN_00504ef0(...);
int FUN_00504f30(...);
void __fastcall FUN_00505110(int arg1, int _edx, undefined4 *arg2);
void __fastcall FUN_00505140(int arg1, int _edx, undefined4 *arg2);
int FUN_005051c0(...);
undefined4  FUN_00505210(undefined4 *arg1, int *arg2, char arg3);
void __fastcall FUN_00505240(float *arg1, int _edx, float *arg2, float *arg3);
int FUN_00505290(...);
int FUN_005052d0(...);
float10 __fastcall FUN_00505300(int arg1);
int __fastcall FUN_00505330(int arg1);
undefined4 __fastcall FUN_00505350(int *arg1, int _edx, int arg2, int arg3);
undefined1  IsCameraFollowUpdating_00505400();
int FUN_00505410(...);
undefined4 __fastcall QueryInterface_00505480(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall FUN_00505560(int arg1, int _edx, undefined4 *arg2);
undefined4 __fastcall FUN_005055c0(int *arg1);
char __fastcall FUN_00505690(int *arg1);
void  FUN_00505730(int arg1);
void __fastcall SetSpeedFromBehaviorTemplate_00505780(int *arg1, int _edx, int arg2);
void __fastcall HandleReachedRouteDestination_00505820(int *arg1);
void __fastcall FUN_00505880(int *arg1, int _edx, undefined4 arg2);
void __fastcall UpdateEffects_00505940(int arg1);
int FUN_004334b0(...);
int FUN_004fb180(...);
int FUN_004fd8a0(...);
int FUN_004fdcf0(...);
int FUN_00502520(...);
int FUN_00513e60(...);
int FUN_0052fa60(...);
int FUN_00532190(...);
int FUN_005d6890(...);
int FUN_005d71f0(...);
int FUN_006da8d0(...);
int FUN_0090cf63(...);
int FUN_00913a14(...);
int FUN_00913a46(...);
int FUN_009f0090(...);
extern undefined DAT_00b21b00;
extern undefined DAT_00b21b94;
extern undefined DAT_00b43cec;
extern undefined DAT_00b43cf4;
extern undefined DAT_00b43d1c;
extern undefined PTR_FUN_00a94e80;
extern undefined PTR_FUN_00a94e90;
extern undefined PTR_FUN_00a94ea8;
extern undefined PTR_FUN_00a94f0c;
extern undefined PTR_FUN_00a94f28;
extern undefined PTR_FUN_00a94fb0;
extern undefined PTR_FUN_00a95390;
extern undefined PTR_FUN_00a9539c;

void  Write_00504BF0(int *arg1);
void __fastcall FUN_00504c40(int *arg1);
void  FUN_00504c70(int *arg1, undefined4 arg2, int *arg3, int arg4, int *arg5);
void  FUN_00504cb0(int *arg1, undefined4 arg2, int *arg3, int arg4, int *arg5);
undefined4  FUN_00505210(undefined4 *arg1, int *arg2, char arg3);
void __fastcall FUN_00505240(float *arg1, int _edx, float *arg2, float *arg3);
float10 __fastcall FUN_00505300(int arg1);
int __fastcall FUN_00505330(int arg1);
undefined4 __fastcall FUN_00505350(int *arg1, int _edx, int arg2, int arg3);
undefined4 __fastcall QueryInterface_00505480(int *arg1, int _edx, uint arg2, int *arg3);
undefined4 __fastcall FUN_005055c0(int *arg1);
char __fastcall FUN_00505690(int *arg1);
void  FUN_00505730(int arg1);
void __fastcall SetSpeedFromBehaviorTemplate_00505780(int *arg1, int _edx, int arg2);
void __fastcall HandleReachedRouteDestination_00505820(int *arg1);
void __fastcall FUN_00505880(int *arg1, int _edx, undefined4 arg2);
void __fastcall UpdateEffects_00505940(int arg1);

class cSC4EmergencyVehicle_00505040
{
public:
  void SetCallNumber(ushort newCallNumber);

  char unknown_0x000[0x2ca];
  ushort callNumber;
};

#pragma code_seg(".text$00505040")
void cSC4EmergencyVehicle_00505040::SetCallNumber(ushort newCallNumber)
{
  callNumber = newCallNumber;
}

#pragma code_seg(".text$00505110")
void __fastcall FUN_00505110(int arg1, int _edx, undefined4 *arg2)
{
  *(undefined4 *)(arg1 + 0x264) = *arg2;
  *(undefined4 *)(arg1 + 0x268) = arg2[1];
  *(undefined4 *)(arg1 + 0x26c) = arg2[2];
  return;
}

#pragma code_seg(".text$00505140")
void __fastcall FUN_00505140(int arg1, int _edx, undefined4 *arg2)
{
  *(undefined4 *)(arg1 + 0x270) = *arg2;
  *(undefined4 *)(arg1 + 0x274) = arg2[1];
  *(undefined4 *)(arg1 + 0x278) = arg2[2];
  return;
}

#pragma code_seg(".text$00505400")
undefined1  IsCameraFollowUpdating_00505400()
{
  return DAT_00b21b94;
}

class cSC4Automaton_00505520
{
public:
  void GetPosition(float *target);

  char unknown_0x00[0x40];
  float position[3];
};

#pragma code_seg(".text$00505520")
void cSC4Automaton_00505520::GetPosition(float *target)
{
  target[0] = position[0];
  target[1] = position[1];
  target[2] = position[2];
}

#pragma code_seg(".text$00505560")
void __fastcall FUN_00505560(int arg1, int _edx, undefined4 *arg2)
{
  *(undefined4 *)(arg1 + 0x4c) = *arg2;
  *(undefined4 *)(arg1 + 0x50) = arg2[1];
  *(undefined4 *)(arg1 + 0x54) = arg2[2];
  return;
}

// Offsets are counted from the interface part at +4 of the object, where "this" points.
class cSC4Automaton_00505580
{
public:
  void GetBoundingBox(float *minCorner, float *maxCorner);

  char unknown_0x000[0x16c];
  float boundsMin[3];
  float boundsMax[3];
};

#pragma code_seg(".text$00505580")
void cSC4Automaton_00505580::GetBoundingBox(float *minCorner, float *maxCorner)
{
  minCorner[0] = boundsMin[0];
  minCorner[1] = boundsMin[1];
  minCorner[2] = boundsMin[2];
  maxCorner[0] = boundsMax[0];
  maxCorner[1] = boundsMax[1];
  maxCorner[2] = boundsMax[2];
}
#pragma code_seg()
