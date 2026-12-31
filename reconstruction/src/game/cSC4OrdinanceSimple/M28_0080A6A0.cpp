typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FUN_008095c0(int arg1, int _edx, int *arg2);
int __fastcall FUN_00809600(int arg1, int _edx, uint *arg2);
void __fastcall FUN_00809690(int arg1, int _edx, int *arg2);
int __fastcall FUN_00809710(int arg1, int _edx, int *arg2);
uint * __fastcall FUN_008097b0(int arg1, int _edx, uint *arg2);
unsigned int * __fastcall FUN_00809820(int arg1, int _edx, unsigned int *arg2);
void  FUN_00809920();
void  FUN_00809930();
void  FUN_00809940();
void  FUN_00809950();
void  FUN_00809960();
void  FUN_00809970();
void  FUN_00809980();
void  FUN_00809990();
void  FUN_008099a0();
void  FUN_008099c0();
void  FUN_008099d0();
void  FUN_008099e0();
unsigned int __fastcall FUN_008099f0(int arg1, int _edx, int *arg2);
void __fastcall FUN_00809b00(int arg1, int _edx, int arg2);
void __fastcall FUN_00809b90(int arg1, int _edx, unsigned int *arg2, int *arg3);
void __fastcall FUN_00809e10(int arg1, int _edx, uint arg2, unsigned int *arg3);
void  FUN_0080a6a0(unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, int arg5, int arg6);
void  FUN_0080a6d0(unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, int arg5, int arg6);
void  FUN_0080a700(int arg1);
unsigned int  FUN_0080a720(unsigned int arg1, unsigned int arg2, unsigned int *arg3, unsigned int *arg4);
int  FUN_0080ae80(unsigned int arg1, int arg2);
void  FUN_0080aef0(unsigned int arg1, uint arg2, uint *arg3);
void __fastcall FUN_0080b020(int arg1, int _edx, int *arg2, unsigned int *arg3);
void __fastcall FUN_0080b090(int arg1, int _edx, int *arg2, uint *arg3);
void __fastcall FUN_0080b320(int arg1, int _edx, int *arg2, int arg3);
void  FUN_0080b490(float *arg1, float *arg2, float *arg3, float *arg4);
int FUN_008d1030(...);
int FUN_008d1a30(...);
extern unsigned char DAT_00abd774;
extern unsigned char PTR_FUN_00abd85c;
extern unsigned char PTR_FUN_00abd86c;
extern unsigned char PTR_FUN_00abd884;
extern unsigned char PTR_FUN_00abd8b8;
extern unsigned char PTR_FUN_00abd8c8;
extern unsigned char PTR_FUN_00abd92c;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00abd800;
extern unsigned char PTR_PTR_00abd84c;

void __fastcall FUN_008095c0(int arg1, int _edx, int *arg2);
int __fastcall FUN_00809600(int arg1, int _edx, uint *arg2);
void __fastcall FUN_00809690(int arg1, int _edx, int *arg2);
int __fastcall FUN_00809710(int arg1, int _edx, int *arg2);
uint * __fastcall FUN_008097b0(int arg1, int _edx, uint *arg2);
unsigned int * __fastcall FUN_00809820(int arg1, int _edx, unsigned int *arg2);
void  FUN_00809920();
void  FUN_00809930();
void  FUN_00809940();
void  FUN_00809950();
void  FUN_00809960();
void  FUN_00809970();
void  FUN_00809980();
void  FUN_00809990();
void  FUN_008099a0();
void  FUN_008099c0();
void  FUN_008099d0();
void  FUN_008099e0();
unsigned int __fastcall FUN_008099f0(int arg1, int _edx, int *arg2);
void __fastcall FUN_00809b00(int arg1, int _edx, int arg2);
void __fastcall FUN_00809b90(int arg1, int _edx, unsigned int *arg2, int *arg3);
void __fastcall FUN_00809e10(int arg1, int _edx, uint arg2, unsigned int *arg3);
void  FUN_0080a700(int arg1);
unsigned int  FUN_0080a720(unsigned int arg1, unsigned int arg2, unsigned int *arg3, unsigned int *arg4);
int  FUN_0080ae80(unsigned int arg1, int arg2);
void  FUN_0080aef0(unsigned int arg1, uint arg2, uint *arg3);
void __fastcall FUN_0080b020(int arg1, int _edx, int *arg2, unsigned int *arg3);
void __fastcall FUN_0080b090(int arg1, int _edx, int *arg2, uint *arg3);
void __fastcall FUN_0080b320(int arg1, int _edx, int *arg2, int arg3);
void  FUN_0080b490(float *arg1, float *arg2, float *arg3, float *arg4);

#pragma code_seg(".text$0080A6A0")
void  FUN_0080a6a0(unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, int arg5, int arg6)
{
  FUN_008d1030(arg1,arg3,arg2,arg5 >> 2,arg5 >> 2,arg6 >> 2);
  return;
}

#pragma code_seg(".text$0080A6D0")
void  FUN_0080a6d0(unsigned int arg1, unsigned int arg2, unsigned int arg3, unsigned int arg4, int arg5, int arg6)
{
  FUN_008d1a30(arg1,arg3,arg2,arg5 >> 2,arg5 >> 2,arg6 >> 2);
  return;
}

class cSC4OrdinanceSimple_0080BBB0
{
public:
  bool SetEnabled(bool isEnabled);

  char unknown_0x00[0x93];
  bool enabled;
};

#pragma code_seg(".text$0080BBB0")
bool cSC4OrdinanceSimple_0080BBB0::SetEnabled(bool isEnabled)
{
  enabled = isEnabled;
  return true;
}
#pragma code_seg()
