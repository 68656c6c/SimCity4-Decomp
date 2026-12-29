//@@block 004F22C0
typedef unsigned char undefined;
void  ReadTunerVariables_004F22C0();
int FUN_005fd480(...);
extern undefined DAT_00b09884;
extern undefined DAT_00b09888;
extern undefined DAT_00b0988c;
extern undefined DAT_00b21a3c;
extern undefined DAT_00b21a40;
extern undefined DAT_00b43ca8;































#pragma code_seg(".text$004F22C0")
struct I4F22 { virtual void a0(); virtual void a1(); virtual void Release(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual int Get7(); };
struct R4F22 { virtual void a0(); virtual void a1(); virtual void vfn_0x8(); virtual bool Get(int *key, unsigned id, I4F22 **out, int a, int b); };
void  ReadTunerVariables_004F22C0()
{
  I4F22 *pi3;
  int loc_c [3];
  int u2;

  loc_c[0] = 0x6534284a;
  loc_c[1] = 0xca25875d;
  loc_c[2] = 0x6a359c5d;
  if ((*(R4F22**)&DAT_00b43ca8)->Get(loc_c,0xa52160f5,&pi3,0,0)) {
    u2 = pi3->Get7();
    FUN_005fd480(u2,0x4a7cb3ba,&DAT_00b21a3c);
    FUN_005fd480(u2,0x4a7cb3bb,&DAT_00b21a40);
    FUN_005fd480(u2,0x4a7cb3bc,&DAT_00b09884);
    FUN_005fd480(u2,0x4a7cb3bd,&DAT_00b09888);
    FUN_005fd480(u2,0x4a7cb3bf,&DAT_00b0988c);
    pi3->Release();
  }
  return;
}














