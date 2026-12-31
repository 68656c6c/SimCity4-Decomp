typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
int  FUN_005763f0();
void __fastcall FUN_00576580(int arg1);
void __fastcall FUN_00576b10(int arg1, int _edx, int arg2);
unsigned int  FUN_00576b80(int *arg1);
unsigned int __fastcall FUN_00576e70(int arg1, int _edx, int *arg2);
int __fastcall FUN_00576ef0(int arg1);
void __fastcall GetLocation_00576F60(int arg1);
void __fastcall FUN_005771b0(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_005773c0(int *arg1, int _edx, char arg2);
void __fastcall FUN_00577460(int arg1);
unsigned int __fastcall GetMostRecentDisasterLocation_005775E0(int arg1, int _edx, int arg2, unsigned int *arg3, unsigned int *arg4);
void  FUN_00577730(int arg1);
unsigned int __fastcall FUN_00577770(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4);
unsigned int __fastcall FUN_00577920(int arg1, int _edx, int arg2, int *arg3, unsigned int *arg4, unsigned int *arg5);
int __fastcall FUN_00577990(int arg1);
void __fastcall FUN_005779c0(int arg1);
void __fastcall FUN_00577ef0(int arg1);
extern unsigned char DAT_00b0a1ac;
extern unsigned char DAT_00b22ad9;
extern unsigned char DAT_00b22adc;
extern unsigned char DAT_00b43cb8;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d5c;
extern unsigned char DAT_00b43d78;
extern unsigned char DAT_00b43d98;
extern unsigned char PTR_FUN_00a9e130;
extern unsigned char PTR_FUN_00a9e140;
extern unsigned char PTR_FUN_00a9e160;
extern unsigned char PTR_FUN_00a9e190;
extern unsigned char PTR_FUN_00a9e1a8;
extern unsigned char PTR_FUN_00a9e1b8;
extern unsigned char PTR_FUN_00a9e1e8;
extern unsigned char PTR_FUN_00a9e248;
extern unsigned char PTR_FUN_00a9e258;
extern unsigned char PTR_FUN_00a9e27c;
extern unsigned char PTR_FUN_00a9e324;
extern unsigned char PTR_FUN_00a9e334;
extern unsigned char PTR_FUN_00a9e364;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a9e20c;
extern unsigned char PTR_PTR_00a9e224;
extern unsigned char PTR_PTR_00a9e2f4;

int  FUN_005763f0();
void __fastcall FUN_00576580(int arg1);
void __fastcall FUN_00576b10(int arg1, int _edx, int arg2);
unsigned int  FUN_00576b80(int *arg1);
unsigned int __fastcall FUN_00576e70(int arg1, int _edx, int *arg2);
void __fastcall GetLocation_00576F60(int arg1);
void __fastcall FUN_005771b0(int arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_005773c0(int *arg1, int _edx, char arg2);
void __fastcall FUN_00577460(int arg1);
unsigned int __fastcall GetMostRecentDisasterLocation_005775E0(int arg1, int _edx, int arg2, unsigned int *arg3, unsigned int *arg4);
void  FUN_00577730(int arg1);
unsigned int __fastcall FUN_00577770(int arg1, int _edx, unsigned int *arg2, unsigned int *arg3, unsigned int *arg4);
unsigned int __fastcall FUN_00577920(int arg1, int _edx, int arg2, int *arg3, unsigned int *arg4, unsigned int *arg5);
int __fastcall FUN_00577990(int arg1);
void __fastcall FUN_005779c0(int arg1);
void __fastcall FUN_00577ef0(int arg1);

#pragma code_seg(".text$00576EF0")
int __fastcall FUN_00576ef0(int arg1)
{
  if (*(int *)(arg1 + 0x1c) != 0) {
    return *(int *)(arg1 + 0x1c) + 8;
  }
  return 0;
}

// Offsets are counted from the interface part at +8 of the object, where "this" points.
class cSC4DisasterLayer_00577680
{
public:
  struct DisasterLocation
  {
    char unknown_0x00[0x14];
  };

  int GetDisasterLocationCount();

  char unknown_0x00[0xc4];
  DisasterLocation *locations;
  DisasterLocation *locationsEnd;
};

#pragma code_seg(".text$00577680")
int cSC4DisasterLayer_00577680::GetDisasterLocationCount()
{
  return locationsEnd - locations;
}
#pragma code_seg()
