typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FUN_005b6390(int arg1);
void __fastcall FUN_005b7030(int arg1, int _edx, int arg2);
void __fastcall FUN_005b7170(int arg1);
void __fastcall FUN_005b74c0(int arg1, int _edx, unsigned int arg2);
bool  FUN_005b7540(int *arg1);
void __fastcall FUN_005b8410(int arg1);
void __fastcall FUN_005b84c0(int arg1, int _edx, char *arg2);
void __fastcall FUN_005b96e0(int arg1);
void __fastcall Shutdown_005B9CC0(int *arg1);
unsigned char __fastcall FUN_005b9d30(int arg1);
unsigned int __fastcall FUN_005b9d40(int *arg1);
void __fastcall FinalRelease_005B9DD0(int *arg1);
int __fastcall FUN_005b9df0(int arg1);
void  FUN_005ba080(float *arg1, float *arg2, float *arg3, float *arg4);
void  FUN_005ba180(float *arg1, float *arg2, float *arg3, float *arg4);
void  FUN_005ba210(float *arg1, float *arg2, float *arg3, float *arg4);
void __fastcall FUN_005bad50(unsigned int *arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_005bada0(unsigned int *arg1, int _edx, unsigned int *arg2);
extern unsigned char DAT_00aa0cf4;
extern unsigned char DAT_00b0a664;
extern unsigned char DAT_00b0a668;
extern unsigned char DAT_00b0a688;
extern unsigned char DAT_00b0a6a0;
extern unsigned char DAT_00b22d70;
extern unsigned char DAT_00b22e20;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b62674;
extern unsigned char PTR_FUN_00aa0f48;

void __fastcall FUN_005b6390(int arg1);
void __fastcall FUN_005b7030(int arg1, int _edx, int arg2);
void __fastcall FUN_005b7170(int arg1);
void __fastcall FUN_005b74c0(int arg1, int _edx, unsigned int arg2);
bool  FUN_005b7540(int *arg1);
void __fastcall FUN_005b8410(int arg1);
void __fastcall FUN_005b84c0(int arg1, int _edx, char *arg2);
void __fastcall FUN_005b96e0(int arg1);
void __fastcall Shutdown_005B9CC0(int *arg1);
unsigned int __fastcall FUN_005b9d40(int *arg1);
void __fastcall FinalRelease_005B9DD0(int *arg1);
int __fastcall FUN_005b9df0(int arg1);
void  FUN_005ba080(float *arg1, float *arg2, float *arg3, float *arg4);
void  FUN_005ba180(float *arg1, float *arg2, float *arg3, float *arg4);
void  FUN_005ba210(float *arg1, float *arg2, float *arg3, float *arg4);
void __fastcall FUN_005bad50(unsigned int *arg1, int _edx, unsigned int *arg2);
void __fastcall FUN_005bada0(unsigned int *arg1, int _edx, unsigned int *arg2);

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
unsigned char __fastcall FUN_005b9d30(int arg1)
{
  return *(unsigned char *)(arg1 + 0xc);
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
