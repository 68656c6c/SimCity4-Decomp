typedef unsigned int uint; typedef unsigned char byte;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
unsigned int  FUN_006e5f00();
int __fastcall FUN_006e5f20(int *arg1);
unsigned int __fastcall FUN_006e8e20(int arg1, int _edx, int *arg2);
void __fastcall FUN_006e8f10(unsigned int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7, unsigned int arg8);
unsigned int __fastcall FUN_006e8f50(int arg1, int _edx, int *arg2);
void __fastcall FinalRelease_006E8FB0(int *arg1);
unsigned int __fastcall QueryInterface_006E8FD0(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall FUN_006e9050(int *arg1, int _edx, byte arg2);
void __fastcall FUN_006e9120(int arg1, int _edx, unsigned int arg2);
void  FUN_006e9150(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
void __fastcall FUN_006e9210(int arg1);
unsigned char __fastcall FUN_006e9250(int arg1, int _edx, int arg2, int *arg3);
int __fastcall GetNumPorts_006E94C0(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_006e9620(int arg1, int _edx, float *arg2, float arg3, int arg4);
unsigned int __fastcall FUN_006e9850(int arg1, int _edx, int *arg2);
void __fastcall FUN_006e9900(int arg1, int _edx, float *arg2);
unsigned int __fastcall FUN_006e9bd0(int *arg1);
unsigned int  GetGZCLSID_006E9CE0();
void __fastcall FUN_006e9ea0(int arg1, int _edx, int *arg2, unsigned int arg3, int arg4);
unsigned int  FUN_006eabb0();
unsigned int __fastcall QueryInterface_006EABC0(int *arg1, int _edx, uint arg2, int *arg3);
extern unsigned char DAT_00b0d418;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b43d08;
extern unsigned char DAT_00b43dc0;
extern unsigned char DAT_00b4a5a8;
extern unsigned char PTR_FUN_00ab2760;
extern unsigned char PTR_FUN_00ab2768;
extern unsigned char PTR_FUN_00ab2780;
extern unsigned char PTR_FUN_00ab2790;
extern unsigned char PTR_FUN_00ab27dc;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;

unsigned int  FUN_006e5f00();
int __fastcall FUN_006e5f20(int *arg1);
unsigned int __fastcall FUN_006e8e20(int arg1, int _edx, int *arg2);
void __fastcall FUN_006e8f10(unsigned int *arg1, int _edx, unsigned int arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7, unsigned int arg8);
unsigned int __fastcall FUN_006e8f50(int arg1, int _edx, int *arg2);
void __fastcall FinalRelease_006E8FB0(int *arg1);
unsigned int __fastcall QueryInterface_006E8FD0(int *arg1, int _edx, uint arg2, int *arg3);
void __fastcall FUN_006e9050(int *arg1, int _edx, byte arg2);
void __fastcall FUN_006e9120(int arg1, int _edx, unsigned int arg2);
void  FUN_006e9150(unsigned int *arg1, unsigned int *arg2, unsigned int *arg3);
void __fastcall FUN_006e9210(int arg1);
unsigned char __fastcall FUN_006e9250(int arg1, int _edx, int arg2, int *arg3);
int __fastcall GetNumPorts_006E94C0(int arg1, int _edx, uint arg2, uint arg3);
void __fastcall FUN_006e9620(int arg1, int _edx, float *arg2, float arg3, int arg4);
unsigned int __fastcall FUN_006e9850(int arg1, int _edx, int *arg2);
void __fastcall FUN_006e9900(int arg1, int _edx, float *arg2);
unsigned int __fastcall FUN_006e9bd0(int *arg1);
void __fastcall FUN_006e9ea0(int arg1, int _edx, int *arg2, unsigned int arg3, int arg4);
unsigned int __fastcall QueryInterface_006EABC0(int *arg1, int _edx, uint arg2, int *arg3);

class cSC4PortDeveloper_006E8F90
{
public:
  virtual int vfn_0x00();
  virtual int vfn_0x04();
  virtual int Release();
  virtual int vfn_0x0c();
  virtual int vfn_0x10();
  virtual int vfn_0x14();
  virtual int vfn_0x18();
  virtual int vfn_0x1c();
  virtual int vfn_0x20();
  virtual int vfn_0x24();
  virtual int vfn_0x28();
  virtual int vfn_0x2c();

  char unknown_0x04[0xc];
  int refCount;
};

#pragma code_seg(".text$006E8F90")
int cSC4PortDeveloper_006E8F90::Release()
{
  if (refCount > 1) {
    return --refCount;
  }
  vfn_0x2c();
  return 0;
}

#pragma code_seg(".text$006E9CE0")
unsigned int  GetGZCLSID_006E9CE0()
{
  return 0xa2c4eee;
}

#pragma code_seg(".text$006EABB0")
unsigned int  FUN_006eabb0()
{
  return 0x990c005;
}
#pragma code_seg()
