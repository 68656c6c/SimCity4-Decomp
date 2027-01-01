typedef unsigned int uint; typedef unsigned short ushort;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void  Write_00504BF0(int *arg1);
void __fastcall FUN_00504c40(int *arg1);
void  FUN_00504c70(int *arg1, unsigned int arg2, int *arg3, int arg4, int *arg5);
void  FUN_00504cb0(int *arg1, unsigned int arg2, int *arg3, int arg4, int *arg5);
void __fastcall FUN_00505110(int arg1, int _edx, unsigned int *arg2);
void __fastcall SetPrevOrient(int arg1, int _edx, unsigned int *arg2);
unsigned int  FUN_00505210(unsigned int *arg1, int *arg2, char arg3);
void __fastcall FUN_00505240(float *arg1, int _edx, float *arg2, float *arg3);
double __fastcall FUN_00505300(int arg1);
int __fastcall FUN_00505330(int arg1);
unsigned int __fastcall FUN_00505350(int *arg1, int _edx, int arg2, int arg3);
unsigned char  IsCameraFollowUpdating_00505400();
unsigned int __fastcall QueryInterface_00505480(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall SetDestination(int arg1, int _edx, unsigned int *arg2);
unsigned int __fastcall FUN_005055c0(int *arg1);
char __fastcall FUN_00505690(int *arg1);
void  FUN_00505730(int arg1);
void __fastcall SetSpeedFromBehaviorTemplate_00505780(int *arg1, int _edx, int arg2);
void __fastcall HandleReachedRouteDestination_00505820(int *arg1);
void __fastcall FUN_00505880(int *arg1, int _edx, unsigned int arg2);
void __fastcall UpdateEffects_00505940(int arg1);
extern unsigned char DAT_00b21b00;
extern unsigned char DAT_00b21b94;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43cf4;
extern unsigned char DAT_00b43d1c;
extern unsigned char PTR_FUN_00a94e80;
extern unsigned char PTR_FUN_00a94e90;
extern unsigned char PTR_FUN_00a94ea8;
extern unsigned char PTR_FUN_00a94f0c;
extern unsigned char PTR_FUN_00a94f28;
extern unsigned char PTR_FUN_00a94fb0;
extern unsigned char PTR_FUN_00a95390;
extern unsigned char PTR_FUN_00a9539c;

void  Write_00504BF0(int *arg1);
void __fastcall FUN_00504c40(int *arg1);
void  FUN_00504c70(int *arg1, unsigned int arg2, int *arg3, int arg4, int *arg5);
void  FUN_00504cb0(int *arg1, unsigned int arg2, int *arg3, int arg4, int *arg5);
unsigned int  FUN_00505210(unsigned int *arg1, int *arg2, char arg3);
void __fastcall FUN_00505240(float *arg1, int _edx, float *arg2, float *arg3);
double __fastcall FUN_00505300(int arg1);
int __fastcall FUN_00505330(int arg1);
unsigned int __fastcall FUN_00505350(int *arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall QueryInterface_00505480(int *arg1, int _edx, uint arg2, int *arg3);
unsigned int __fastcall FUN_005055c0(int *arg1);
char __fastcall FUN_00505690(int *arg1);
void  FUN_00505730(int arg1);
void __fastcall SetSpeedFromBehaviorTemplate_00505780(int *arg1, int _edx, int arg2);
void __fastcall HandleReachedRouteDestination_00505820(int *arg1);
void __fastcall FUN_00505880(int *arg1, int _edx, unsigned int arg2);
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
void __fastcall FUN_00505110(int arg1, int _edx, unsigned int *arg2)
{
  *(unsigned int *)(arg1 + 0x264) = *arg2;
  *(unsigned int *)(arg1 + 0x268) = arg2[1];
  *(unsigned int *)(arg1 + 0x26c) = arg2[2];
  return;
}

#pragma code_seg(".text$00505140")
void __fastcall SetPrevOrient(int arg1, int _edx, unsigned int *arg2)
{
  *(unsigned int *)(arg1 + 0x270) = *arg2;
  *(unsigned int *)(arg1 + 0x274) = arg2[1];
  *(unsigned int *)(arg1 + 0x278) = arg2[2];
  return;
}

#pragma code_seg(".text$00505400")
unsigned char  IsCameraFollowUpdating_00505400()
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
void __fastcall SetDestination(int arg1, int _edx, unsigned int *arg2)
{
  *(unsigned int *)(arg1 + 0x4c) = *arg2;
  *(unsigned int *)(arg1 + 0x50) = arg2[1];
  *(unsigned int *)(arg1 + 0x54) = arg2[2];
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
