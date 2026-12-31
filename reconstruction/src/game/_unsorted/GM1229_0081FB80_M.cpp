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








































#define G9_4(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3();
#define G9_16(p) G9_4(p##a) G9_4(p##b) G9_4(p##c) G9_4(p##d)
struct I81FA { G9_16(a) G9_16(b) G9_16(c) G9_4(d) G9_4(e) G9_4(f) virtual void q0(); virtual void q1(); virtual void q2(); virtual bool s63(int *, int, char *); };
struct I81FB {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void s8(int, int, int); };
class cRZNetStreamSocket_0081FB80
{
public:
  bool Accept(int *arg2, char *arg3);

  char unknown_0x00[0x34];
  int unknown_0x34;
  int unknown_0x38;
  int unknown_0x3c;
};

#pragma code_seg(".text$0081FB80")
bool cRZNetStreamSocket_0081FB80::Accept(int *arg2, char *arg3)
{
  bool c1;

  c1 = reinterpret_cast<I81FA *>(this)->s63(arg2 + 2,(int)arg2 + 0x22,arg3);
  if ((c1) && (*arg3 != '\0')) {
    arg2[0x17] = 2;
    ((I81FB *)arg2)->s8(unknown_0x34,unknown_0x38,unknown_0x3c);
  }
  return c1;
}

























































