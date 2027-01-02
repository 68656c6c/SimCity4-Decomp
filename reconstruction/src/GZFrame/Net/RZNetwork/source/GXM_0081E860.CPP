typedef unsigned int uint;
typedef unsigned int uint32_t; typedef int int32_t;
typedef int code(...);
extern unsigned char DAT_00007f00;
extern unsigned char DAT_00007f03;
extern unsigned char DAT_00a916bc;
extern unsigned char DAT_00a916bd;
extern unsigned char DAT_00aa1378;
extern unsigned char DAT_00aa137c;
extern unsigned char DAT_00ac0160;
extern unsigned char DAT_00ac0165;
extern unsigned char DAT_00b4fdb4;
extern unsigned char DAT_00b4fe4c;
extern unsigned char PTR_FUN_00a80810;
extern unsigned char PTR_FUN_00ac003c;
extern unsigned char PTR_FUN_00ac0120;
extern unsigned char PTR_FUN_00ac0130;
extern unsigned char PTR_FUN_00ac0348;
extern unsigned char PTR_FUN_00ac0360;
extern unsigned char PTR_PTR_00a81174;










class cRZNetCommandGenerator_0081E860
{
public:
  virtual int vfn_0x00();
  virtual int vfn_0x04();
  virtual int Release();
  virtual int vfn_0x0c();
  virtual int vfn_0x10();
  virtual int vfn_0x14();
  virtual int vfn_0x18();

  char unknown_0x04[0x8];
  uint refCount;
};

#pragma code_seg(".text$0081E860")
int cRZNetCommandGenerator_0081E860::Release()
{
  if (refCount > 1) {
    return --refCount;
  }
  vfn_0x18();
  return 0;
}



















































































