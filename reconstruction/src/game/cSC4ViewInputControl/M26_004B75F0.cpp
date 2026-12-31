typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
void __fastcall FUN_004b7030(int *arg1, int _edx, int *arg2, int arg3, int arg4, unsigned int arg5, int arg6);
void __fastcall FUN_004b7230(int *arg1);
unsigned int __fastcall FUN_004b72c0(int *arg1);
int * __fastcall FUN_004b75f0(int *arg1);
void __fastcall FUN_004b7e70(int arg1);
void __fastcall ReadTunableValues_004B8220(int arg1);
void __fastcall FUN_004b82f0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall QueryInterface_004B8480(unsigned int arg1, int _edx, int arg2, unsigned int *arg3);
unsigned int __fastcall DoMessage_004B85B0(int arg1, int _edx, int *arg2);
uint __fastcall OnMouseMove_004B8620(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_004b86f0(int arg1);
void __fastcall FUN_004b8860(unsigned int *arg1);
void __fastcall FUN_004b91e0(int arg1);
void __fastcall FUN_004b9250(int arg1, int _edx, int *arg2);
unsigned int __fastcall OnMouseDownL_004B9AE0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int  FUN_004b9d60(int arg1, unsigned int arg2);
void  FUN_004ba120(unsigned int arg1);
void *RZSTLAlloc(unsigned size);
extern unsigned char DAT_00b217fc;
extern unsigned char DAT_00b43ca8;
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char DAT_00b43d04;
extern unsigned char DAT_00b43dc4;
extern unsigned char DAT_00b43dd0;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a86364;
extern unsigned char PTR_FUN_00a90040;
extern unsigned char PTR_FUN_00a900c4;
extern unsigned char PTR_FUN_00a900d8;
extern unsigned char PTR_FUN_00a901a0;
extern unsigned char PTR_PTR_00a81174;

void __fastcall FUN_004b7030(int *arg1, int _edx, int *arg2, int arg3, int arg4, unsigned int arg5, int arg6);
void __fastcall FUN_004b7230(int *arg1);
unsigned int __fastcall FUN_004b72c0(int *arg1);
void __fastcall FUN_004b7e70(int arg1);
void __fastcall ReadTunableValues_004B8220(int arg1);
void __fastcall FUN_004b82f0(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int __fastcall QueryInterface_004B8480(unsigned int arg1, int _edx, int arg2, unsigned int *arg3);
unsigned int __fastcall DoMessage_004B85B0(int arg1, int _edx, int *arg2);
uint __fastcall OnMouseMove_004B8620(int arg1, int _edx, unsigned int arg2, unsigned int arg3);
void __fastcall FUN_004b86f0(int arg1);
void __fastcall FUN_004b8860(unsigned int *arg1);
void __fastcall FUN_004b91e0(int arg1);
void __fastcall FUN_004b9250(int arg1, int _edx, int *arg2);
unsigned int __fastcall OnMouseDownL_004B9AE0(int *arg1, int _edx, unsigned int arg2, unsigned int arg3);
unsigned int  FUN_004b9d60(int arg1, unsigned int arg2);
void  FUN_004ba120(unsigned int arg1);

#pragma code_seg(".text$004B75F0")
int * __fastcall FUN_004b75f0(int *arg1)
{
  unsigned char *pu1;
  
  *arg1 = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x28);
  *arg1 = (int)pu1;
  arg1[1] = 0;
  *pu1 = 0;
  *(unsigned int *)(*arg1 + 4) = 0;
  *(int *)(*arg1 + 8) = *arg1;
  *(int *)(*arg1 + 0xc) = *arg1;
  arg1[3] = 0;
  pu1 = (unsigned char *)RZSTLAlloc(0x28);
  arg1[3] = (int)pu1;
  arg1[4] = 0;
  *pu1 = 0;
  *(unsigned int *)(arg1[3] + 4) = 0;
  *(int *)(arg1[3] + 8) = arg1[3];
  *(int *)(arg1[3] + 0xc) = arg1[3];
  arg1[6] = 0;
  return arg1;
}

class cSC4ViewInputControl_004B9E20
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
  virtual int vfn_0x30();
  virtual int vfn_0x34();
  virtual int vfn_0x38();
  virtual int vfn_0x3c();
  virtual int vfn_0x40();
  virtual int vfn_0x44();
  virtual int vfn_0x48();
  virtual int vfn_0x4c();
  virtual int vfn_0x50();
  virtual int vfn_0x54();
  virtual int vfn_0x58();
  virtual int vfn_0x5c();
  virtual int vfn_0x60();
  virtual int vfn_0x64();
  virtual int vfn_0x68();
  virtual int vfn_0x6c();
  virtual int vfn_0x70();
  virtual int vfn_0x74();

  char unknown_0x04[0x4];
  uint refCount;
};

#pragma code_seg(".text$004B9E20")
int cSC4ViewInputControl_004B9E20::Release()
{
  if (refCount > 1) {
    return --refCount;
  }
  vfn_0x74();
  return 0;
}
#pragma code_seg()
