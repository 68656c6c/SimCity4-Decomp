//@@block 006B8C70
typedef unsigned char undefined;
void  ReadTuningParams_006B8C70();
int FUN_005fd390(...);
int FUN_005fd480(...);
int FUN_005fd4b0(...);
int FUN_005fd4f0(...);
extern undefined DAT_00b0d2a4;
extern undefined DAT_00b0d2a8;
extern undefined DAT_00b0d2ac;
extern undefined DAT_00b0d2b0;
extern undefined DAT_00b0d2b4;
extern undefined DAT_00b0d2b8;
extern undefined DAT_00b0d2bc;
extern undefined DAT_00b43ca8;
extern undefined DAT_00b490a8;





























































#pragma code_seg(".text$006B8C70")
struct R6B8C70 { virtual void a0(); virtual void a1(); virtual void Release(); virtual void a3();
  virtual void a4(); virtual void a5(); virtual void a6(); virtual int Get1C(); };
struct M6B8C70 { virtual void a0(); virtual void a1(); virtual void vfn_0x8();
  virtual bool Get(int *key, unsigned id, R6B8C70 **out, int a, int b); };
void  ReadTuningParams_006B8C70()
{
  int u2;
  R6B8C70 *res;
  int loc_c [3];

  loc_c[0] = 0x6534284a;
  loc_c[1] = 0x67cd5fa1;
  loc_c[2] = 0x6a2806af;
  if ((*(M6B8C70 **)&DAT_00b43ca8)->Get(loc_c,0xa52160f5,&res,0,0)) {
    u2 = res->Get1C();
    FUN_005fd4f0(u2,0x4a280510,&DAT_00b0d2a4);
    FUN_005fd4f0(u2,0x4a280513,&DAT_00b0d2a8);
    FUN_005fd480(u2,0x4a677e5b,&DAT_00b0d2ac);
    FUN_005fd480(u2,0x4a677e5c,&DAT_00b0d2b0);
    FUN_005fd480(u2,0x4a677e5e,&DAT_00b0d2b4);
    FUN_005fd4b0(u2,0x4a677e5f,&DAT_00b490a8);
    FUN_005fd4f0(u2,0x2aa00fe7,&DAT_00b0d2bc);
    FUN_005fd390(u2,0x4a677e5d,&DAT_00b0d2b8);
    res->Release();
  }
  return;
}













































































