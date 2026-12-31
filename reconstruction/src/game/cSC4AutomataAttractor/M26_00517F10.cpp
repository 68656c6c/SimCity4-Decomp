typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
bool __fastcall IsFull_00517ED0(int arg1);
void __fastcall SetOccupant_00517F40(int arg1, int _edx, int *arg2);
bool __fastcall FUN_00518230(int arg1, int _edx, int *arg2);
bool __fastcall FUN_00518270(int arg1, int _edx, int *arg2);
double __fastcall GetRadius_00518310(int arg1);
bool __fastcall FUN_00518350(int arg1);
bool __fastcall FUN_005183d0(int arg1, int _edx, int *arg2);
void  FUN_00518550(int arg1, int arg2, unsigned int arg3);
int  FUN_00518580(int arg1, int arg2, int arg3);
int  FUN_00518620(int arg1, int arg2, int arg3);
unsigned int __fastcall FUN_005188c0(int arg1, int _edx, uint arg2);
unsigned int  FUN_00518930(int *arg1);
void  FUN_00518950();
void __fastcall SetAutomataGroups_00518A00(int arg1);
void __fastcall FUN_00518a20(int arg1);
void  FUN_00518b20(int arg1, int arg2);
void __fastcall FUN_005192c0(int *arg1);
void __fastcall FUN_00519340(int *arg1);
void  FUN_0051a6f0();
extern unsigned char DAT_00b43ccc;
extern unsigned char DAT_00b43cec;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00a95e30;
extern unsigned char PTR_FUN_00a95ee8;
extern unsigned char PTR_FUN_00a96020;
extern unsigned char PTR_FUN_00a96038;
extern unsigned char PTR_FUN_00a96048;
extern unsigned char PTR_FUN_00a96058;
extern unsigned char PTR_FUN_00a960bc;
extern unsigned char PTR_PTR_00a80784;
extern unsigned char PTR_PTR_00a81174;
extern unsigned char PTR_PTR_00a8298c;
extern unsigned char PTR_thunk_FUN_00514f60_00a95e48;
extern unsigned char PTR_thunk_FUN_00514f60_00a95f00;

bool __fastcall IsFull_00517ED0(int arg1);
void __fastcall SetOccupant_00517F40(int arg1, int _edx, int *arg2);
bool __fastcall FUN_00518230(int arg1, int _edx, int *arg2);
bool __fastcall FUN_00518270(int arg1, int _edx, int *arg2);
double __fastcall GetRadius_00518310(int arg1);
bool __fastcall FUN_00518350(int arg1);
bool __fastcall FUN_005183d0(int arg1, int _edx, int *arg2);
void  FUN_00518550(int arg1, int arg2, unsigned int arg3);
int  FUN_00518580(int arg1, int arg2, int arg3);
int  FUN_00518620(int arg1, int arg2, int arg3);
unsigned int __fastcall FUN_005188c0(int arg1, int _edx, uint arg2);
unsigned int  FUN_00518930(int *arg1);
void  FUN_00518950();
void __fastcall SetAutomataGroups_00518A00(int arg1);
void __fastcall FUN_00518a20(int arg1);
void  FUN_00518b20(int arg1, int arg2);
void __fastcall FUN_005192c0(int *arg1);
void __fastcall FUN_00519340(int *arg1);
void  FUN_0051a6f0();

class cSC4AutomataController_00517F10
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
  virtual int vfn_0x78();
  virtual int vfn_0x7c();
  virtual int vfn_0x80();
  virtual int vfn_0x84();
  virtual int vfn_0x88();
  virtual int vfn_0x8c();
  virtual int vfn_0x90();
  virtual int vfn_0x94();
  virtual int vfn_0x98();
  virtual int vfn_0x9c();

  char unknown_0x04[0x1c];
  uint refCount;
};

#pragma code_seg(".text$00517F10")
int cSC4AutomataController_00517F10::Release()
{
  if (refCount > 1) {
    return --refCount;
  }
  vfn_0x9c();
  return 0;
}
#pragma code_seg()
