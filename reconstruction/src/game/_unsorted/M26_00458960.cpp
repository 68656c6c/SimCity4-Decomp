typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
bool __fastcall FUN_004588f0(int arg1, int _edx, unsigned int arg2);
unsigned int  FUN_00458960(unsigned int arg1);
void  FUN_004589b0();
void  FUN_00458a60();
uint __fastcall FUN_00458a90(int arg1, int _edx, int *arg2);
void __fastcall FUN_00458ba0(int arg1, int _edx, float *arg2);
void __fastcall FUN_00458bd0(int arg1, int _edx, float *arg2);
void __fastcall FUN_00458c30(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3);
void __fastcall FUN_00458c90(int *arg1, int _edx, byte arg2);
void __fastcall FUN_00458e60(int arg1, int _edx, int *arg2);
void __fastcall FUN_00459000(int *arg1);
void  FUN_00459170(int *arg1, int *arg2);
void __fastcall FUN_004591e0(unsigned int *arg1);
unsigned int  FUN_00459d80(int arg1);
unsigned int  FUN_0045a560();
/* WARNING: Removing unreachable block (ram,0x0045c555) */ void __fastcall FUN_0045c530(int *arg1, int _edx, uint arg2, unsigned int arg3);
int __fastcall FUN_0045d2e0(int *arg1);
unsigned int  FUN_0045d310(unsigned int arg1, unsigned int arg2, unsigned int arg3, int *arg4);
unsigned int __fastcall FUN_0045d380(int arg1, int _edx, int *arg2);
int __fastcall FUN_0045d460(int arg1, int _edx, uint *arg2);
void __fastcall FUN_0045d5b0(int arg1);
void __fastcall FUN_0045d650(int arg1, int _edx, unsigned int *arg2, unsigned int arg3);
void  FUN_0045d9d0();
extern unsigned char DAT_00000004;
extern unsigned char DAT_00b07f18;
extern unsigned char DAT_00b07f20;
extern unsigned char DAT_00b2147c;
extern unsigned char DAT_00b21480;
extern unsigned char DAT_00b21490;
extern unsigned char DAT_00b21494;
extern unsigned char DAT_00b21498;
extern unsigned char DAT_00b214a8;
extern unsigned char DAT_00b214b0;
extern unsigned char DAT_00b214ba;
extern unsigned char DAT_00b214bc;
extern unsigned char DAT_00b214c0;
extern unsigned char DAT_00b214c8;
extern unsigned char DAT_00b214f0;
extern unsigned char DAT_00b214f4;
extern unsigned char DAT_00b23194;
extern unsigned char DAT_00b43cac;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d58;
extern unsigned char DAT_00b43d68;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a871a0;
extern unsigned char PTR_FUN_00a871b8;
extern unsigned char PTR_FUN_00a8721c;
extern unsigned char PTR_FUN_00a87238;
extern unsigned char PTR_FUN_00a872c0;
extern unsigned char PTR_FUN_00a87870;
extern unsigned char PTR_FUN_00a87888;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a87320;

bool __fastcall FUN_004588f0(int arg1, int _edx, unsigned int arg2);
void  FUN_004589b0();
void  FUN_00458a60();
uint __fastcall FUN_00458a90(int arg1, int _edx, int *arg2);
void __fastcall FUN_00458ba0(int arg1, int _edx, float *arg2);
void __fastcall FUN_00458bd0(int arg1, int _edx, float *arg2);
void __fastcall FUN_00458c90(int *arg1, int _edx, byte arg2);
void __fastcall FUN_00458e60(int arg1, int _edx, int *arg2);
void __fastcall FUN_00459000(int *arg1);
void  FUN_00459170(int *arg1, int *arg2);
void __fastcall FUN_004591e0(unsigned int *arg1);
unsigned int  FUN_00459d80(int arg1);
unsigned int  FUN_0045a560();
/* WARNING: Removing unreachable block (ram,0x0045c555) */ void __fastcall FUN_0045c530(int *arg1, int _edx, uint arg2, unsigned int arg3);
int __fastcall FUN_0045d2e0(int *arg1);
unsigned int  FUN_0045d310(unsigned int arg1, unsigned int arg2, unsigned int arg3, int *arg4);
unsigned int __fastcall FUN_0045d380(int arg1, int _edx, int *arg2);
int __fastcall FUN_0045d460(int arg1, int _edx, uint *arg2);
void __fastcall FUN_0045d5b0(int arg1);
void __fastcall FUN_0045d650(int arg1, int _edx, unsigned int *arg2, unsigned int arg3);
void  FUN_0045d9d0();

#pragma code_seg(".text$00458960")
unsigned int  FUN_00458960(unsigned int arg1)
{
  switch(arg1) {
  case 1:
  case 4:
    return 1;
  case 2:
  case 5:
    return 2;
  case 3:
  case 6:
  case 7:
  case 8:
  case 9:
    return 3;
  default:
    return 0;
  }
}

#pragma code_seg(".text$00458C30")
void __fastcall FUN_00458c30(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3)
{
  *arg2 = *(unsigned int *)(arg1 + 0x38);
  arg2[1] = *(unsigned int *)(arg1 + 0x3c);
  arg2[2] = *(unsigned int *)(arg1 + 0x40);
  *arg3 = *(unsigned int *)(arg1 + 0x44);
  arg3[1] = *(unsigned int *)(arg1 + 0x48);
  arg3[2] = *(unsigned int *)(arg1 + 0x4c);
  return;
}

class cSC4PropOccupant_00458C60
{
public:
  void SetBoundingBox(const float *minCorner, const float *maxCorner);

  char unknown_0x00[0x3c];
  float boundsMin[3];
  float boundsMax[3];
};

#pragma code_seg(".text$00458C60")
void cSC4PropOccupant_00458C60::SetBoundingBox(const float *minCorner, const float *maxCorner)
{
  boundsMin[0] = minCorner[0];
  boundsMin[1] = minCorner[1];
  boundsMin[2] = minCorner[2];
  boundsMax[0] = maxCorner[0];
  boundsMax[1] = maxCorner[1];
  boundsMax[2] = maxCorner[2];
}
#pragma code_seg()
