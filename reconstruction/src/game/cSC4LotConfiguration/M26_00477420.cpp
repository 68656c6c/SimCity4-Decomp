typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FUN_00476980(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
int __fastcall FUN_00476aa0(int arg1);
unsigned int __fastcall FUN_00476fc0(int arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall FUN_00477050(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_00477130(int *arg1, int _edx, uint arg2, int *arg3);
void  FUN_004771d0();
void  FUN_00477320();
void __fastcall FUN_004773d0(int arg1);
void __fastcall FUN_00477600(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_00477770(int *arg1);
void __fastcall FUN_00477790(int *arg1);
int * __fastcall FUN_004778d0(int *arg1, int _edx, int arg2);
void __fastcall FUN_00477910(int *arg1, int _edx, int *arg2, int arg3);
void __fastcall FUN_00477a40(int *arg1, int _edx, int *arg2, int arg3);
byte * __fastcall FUN_00477b10(int arg1, int _edx, uint arg2);
unsigned char  FUN_00477bb0(int *arg1, float *arg2);
void  FUN_00477cb0(uint *arg1, int arg2, uint *arg3, int arg4, char *arg5);
bool __fastcall IsCompatibleWithZoneType_00477D00(int arg1, int _edx, int arg2);
bool __fastcall IsCompatibleWithWealthType_00477D50(int arg1, int _edx, int arg2);
bool __fastcall IsCompatibleWithPurposeType_00477DA0(int arg1, int _edx, int arg2);
unsigned int  FUN_00477e20(unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7);
void __fastcall FUN_004780d0(int arg1, int _edx, unsigned int *arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6);
void __fastcall FUN_00478200(int arg1, int _edx, int *arg2);
void __fastcall FUN_00478360(int arg1);
void __fastcall FUN_00478890(int arg1, int _edx, unsigned char *arg2);
extern unsigned char DAT_00b0942c;
extern unsigned char DAT_00b21668;
extern unsigned char DAT_00b21670;
extern unsigned char DAT_00b43d5c;
extern unsigned char PTR_FUN_00a8cc8c;
extern unsigned char PTR_FUN_00a8cca4;
extern unsigned char PTR_FUN_00a8ccb4;
extern unsigned char PTR_FUN_00a8cd08;
extern unsigned char PTR_FUN_00a8cd20;
extern unsigned char PTR_FUN_00a8cd84;
extern unsigned char PTR_FUN_00a8cda0;
extern unsigned char PTR_FUN_00a8ce28;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a8ce60;

void __fastcall FUN_00476980(int *arg1, int _edx, int *arg2, int arg3, int arg4, uint *arg5, int arg6);
int __fastcall FUN_00476aa0(int arg1);
unsigned int __fastcall FUN_00476fc0(int arg1, int _edx, int arg2, int arg3);
unsigned int __fastcall FUN_00477050(int arg1, int _edx, int *arg2);
unsigned int __fastcall FUN_00477130(int *arg1, int _edx, uint arg2, int *arg3);
void  FUN_004771d0();
void  FUN_00477320();
void __fastcall FUN_004773d0(int arg1);
void __fastcall FUN_00477600(int arg1, int _edx, unsigned int *arg2);
int * __fastcall FUN_004778d0(int *arg1, int _edx, int arg2);
void __fastcall FUN_00477910(int *arg1, int _edx, int *arg2, int arg3);
void __fastcall FUN_00477a40(int *arg1, int _edx, int *arg2, int arg3);
byte * __fastcall FUN_00477b10(int arg1, int _edx, uint arg2);
unsigned char  FUN_00477bb0(int *arg1, float *arg2);
void  FUN_00477cb0(uint *arg1, int arg2, uint *arg3, int arg4, char *arg5);
bool __fastcall IsCompatibleWithZoneType_00477D00(int arg1, int _edx, int arg2);
bool __fastcall IsCompatibleWithWealthType_00477D50(int arg1, int _edx, int arg2);
bool __fastcall IsCompatibleWithPurposeType_00477DA0(int arg1, int _edx, int arg2);
unsigned int  FUN_00477e20(unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7);
void __fastcall FUN_004780d0(int arg1, int _edx, unsigned int *arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6);
void __fastcall FUN_00478200(int arg1, int _edx, int *arg2);
void __fastcall FUN_00478360(int arg1);
void __fastcall FUN_00478890(int arg1, int _edx, unsigned char *arg2);

struct LotConfigurationObject
{
  char unknown_0x00[0x34];
};

// Offsets are counted from the interface part at +4 of the object, where "this" points.
class cSC4LandfillOccupant_00477420
{
public:
  void GetBoundingBox(float *minCorner, float *maxCorner);

  char unknown_0x00[0x40];
  float boundsMin[3];
  float boundsMax[3];
};

#pragma code_seg(".text$00477420")
void cSC4LandfillOccupant_00477420::GetBoundingBox(float *minCorner, float *maxCorner)
{
  minCorner[0] = boundsMin[0];
  minCorner[1] = boundsMin[1];
  minCorner[2] = boundsMin[2];
  maxCorner[0] = boundsMax[0];
  maxCorner[1] = boundsMax[1];
  maxCorner[2] = boundsMax[2];
}

#pragma code_seg(".text$00477770")
void __fastcall FUN_00477770(int *arg1)
{
  int i1;
  
  i1 = arg1[1];
  arg1[1] = i1 + 1;
  if (i1 == 0x1f) {
    arg1[1] = 0;
    *arg1 = *arg1 + 4;
  }
  return;
}

#pragma code_seg(".text$00477790")
void __fastcall FUN_00477790(int *arg1)
{
  int i1;
  
  i1 = arg1[1];
  arg1[1] = i1 + -1;
  if (i1 == 0) {
    arg1[1] = 0x1f;
    *arg1 = *arg1 + -4;
  }
  return;
}

class cSC4LotConfiguration_00477820
{
public:
  void GetSize(uint *width, uint *depth);
  int GetLotConfigurationObjectCount();

  char unknown_0x00[0x20];
  unsigned char sizeX;
  unsigned char sizeZ;
  char unknown_0x22[0x6e];
  LotConfigurationObject *objects;
  LotConfigurationObject *objectsEnd;
};

#pragma code_seg(".text$00477820")
void cSC4LotConfiguration_00477820::GetSize(uint *width, uint *depth)
{
  *width = sizeX;
  *depth = sizeZ;
}

#pragma code_seg(".text$00477AF0")
int cSC4LotConfiguration_00477820::GetLotConfigurationObjectCount()
{
  return objectsEnd - objects;
}
#pragma code_seg()
