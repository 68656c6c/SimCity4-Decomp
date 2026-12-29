typedef unsigned int uint; typedef unsigned char byte; typedef unsigned short ushort;
typedef unsigned char undefined; typedef unsigned char undefined1; typedef unsigned short undefined2;
typedef unsigned int undefined4; typedef unsigned long long undefined8; typedef unsigned long long ulonglong; typedef long long longlong;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...); typedef double float10;
void __fastcall FUN_005b6390(int arg1);
int FUN_005b6c40(...);
void __fastcall FUN_005b7030(int arg1, int _edx, int arg2);
void __fastcall FUN_005b7170(int arg1);
void __fastcall FUN_005b74c0(int arg1, int _edx, undefined4 arg2);
bool  FUN_005b7540(int *arg1);
int FUN_005b7c20(...);
void __fastcall FUN_005b8410(int arg1);
void __fastcall FUN_005b84c0(int arg1, int _edx, char *arg2);
int FUN_005b8540(...);
int FUN_005b87b0(...);
int FUN_005b8b50(...);
void __fastcall FUN_005b96e0(int arg1);
int FUN_005b9790(...);
void __fastcall Shutdown_005B9CC0(int *arg1);
undefined1 __fastcall FUN_005b9d30(int arg1);
undefined4 __fastcall FUN_005b9d40(int *arg1);
int FUN_005b9d90(...);
void __fastcall FinalRelease_005B9DD0(int *arg1);
int __fastcall FUN_005b9df0(int arg1);
int CreateParticle_005B9E20(...);
int FUN_005b9f00(...);
int FUN_005b9f40(...);
int FUN_005b9f50(...);
int AddParticle_005B9F80(...);
int FUN_005b9fc0(...);
void  FUN_005ba080(float *arg1, float *arg2, float *arg3, float *arg4);
void  FUN_005ba180(float *arg1, float *arg2, float *arg3, float *arg4);
void  FUN_005ba210(float *arg1, float *arg2, float *arg3, float *arg4);
int FUN_005ba890(...);
int FUN_005bab40(...);
int FUN_005bad00(...);
void __fastcall FUN_005bad50(undefined4 *arg1, int _edx, undefined4 *arg2);
void __fastcall FUN_005bada0(undefined4 *arg1, int _edx, undefined4 *arg2);
int FUN_005bae40(...);
int FUN_005baea0(...);
int FUN_005baf00(...);
int FUN_004495c0(...);
int FUN_0048ff50(...);
int FUN_005650a0(...);
int FUN_005a61b0(...);
int FUN_005b2730(...);
int FUN_005b2a40(...);
int FUN_005b3cf0(...);
int FUN_005b6600(...);
int FUN_005b7580(...);
int FUN_005b8020(...);
int FUN_005b8290(...);
int FUN_005b8dc0(...);
int FUN_005ba010(...);
int FUN_005ba2f0(...);
int FUN_005e5620(...);
int FUN_005e8c40(...);
int FUN_005ec430(...);
int FUN_005ec4b0(...);
int FUN_005ec510(...);
int FUN_005ec570(...);
int FUN_005ec7c0(...);
int FUN_007d2d20(...);
int FUN_007d31b0(...);
int FUN_007d3290(...);
int FUN_007d4530(...);
int FUN_008090e0(...);
int FUN_0080b680(...);
int FUN_008793ec(...);
int FUN_0090cf54(...);
int FUN_0090cf63(...);
int FUN_0090ffb1(...);
int FUN_00913761(...);
int FUN_00913a5c(...);
extern undefined DAT_00aa0cf4;
extern undefined DAT_00b0a664;
extern undefined DAT_00b0a668;
extern undefined DAT_00b0a688;
extern undefined DAT_00b0a6a0;
extern undefined DAT_00b22d70;
extern undefined DAT_00b22e20;
extern undefined DAT_00b43cec;
extern undefined DAT_00b62674;
extern undefined PTR_FUN_00aa0f48;

void __fastcall FUN_005b6390(int arg1);
void __fastcall FUN_005b7030(int arg1, int _edx, int arg2);
void __fastcall FUN_005b7170(int arg1);
void __fastcall FUN_005b74c0(int arg1, int _edx, undefined4 arg2);
bool  FUN_005b7540(int *arg1);
void __fastcall FUN_005b8410(int arg1);
void __fastcall FUN_005b84c0(int arg1, int _edx, char *arg2);
void __fastcall FUN_005b96e0(int arg1);
void __fastcall Shutdown_005B9CC0(int *arg1);
undefined4 __fastcall FUN_005b9d40(int *arg1);
void __fastcall FinalRelease_005B9DD0(int *arg1);
int __fastcall FUN_005b9df0(int arg1);
void  FUN_005ba080(float *arg1, float *arg2, float *arg3, float *arg4);
void  FUN_005ba180(float *arg1, float *arg2, float *arg3, float *arg4);
void  FUN_005ba210(float *arg1, float *arg2, float *arg3, float *arg4);
void __fastcall FUN_005bad50(undefined4 *arg1, int _edx, undefined4 *arg2);
void __fastcall FUN_005bada0(undefined4 *arg1, int _edx, undefined4 *arg2);

class cSCParticleSimulatorBase_005B9CF0
{
public:
  virtual int vfn_0x00();
  virtual int vfn_0x04();
  bool Start();
  bool IsStarted();
  virtual int Release();
  virtual int vfn_0x0c();
  virtual int vfn_0x10();
  virtual int vfn_0x14();
  virtual int vfn_0x18();
  virtual int vfn_0x1c();
  virtual int vfn_0x20();
  virtual int vfn_0x24();
  virtual int vfn_0x28();

  char unknown_0x04[0x1];
  bool started;
  char unknown_0x06[0x2];
  uint refCount;
  bool unknown_0x0c;
  bool unknown_0x0d;
};

#pragma code_seg(".text$005B9CF0")
bool cSCParticleSimulatorBase_005B9CF0::Start()
{
  if ((!started || unknown_0x0c) && !unknown_0x0d) {
    unknown_0x0c = false;
    unknown_0x0d = false;
    started = true;
    return true;
  }
  return false;
}

#pragma code_seg(".text$005B9D20")
bool cSCParticleSimulatorBase_005B9CF0::IsStarted()
{
  return started;
}

#pragma code_seg(".text$005B9D30")
undefined1 __fastcall FUN_005b9d30(int arg1)
{
  return *(undefined1 *)(arg1 + 0xc);
}

#pragma code_seg(".text$005B9DB0")
int cSCParticleSimulatorBase_005B9CF0::Release()
{
  if (refCount > 1) {
    return --refCount;
  }
  vfn_0x28();
  return 0;
}
#pragma code_seg()
