typedef unsigned long long ulonglong_007B2340;
typedef signed char sbyte_007B2340;
typedef int code(...);
 typedef unsigned short wchar_t;
#define out(x,y) do{}while(0)

/* mac: cSC4WinRegionScreen::GZOnCommand (mac 001a5274, const) */

#pragma code_seg(".text$007B2340")
#define W7B_4_007B2340(a) virtual void a##0(); virtual void a##1(); virtual void a##2(); virtual void a##3();
#define W7B_16_007B2340(a) W7B_4_007B2340(a##0) W7B_4_007B2340(a##1) W7B_4_007B2340(a##2) W7B_4_007B2340(a##3)
struct W7B2340_007B2340 {
  virtual bool QI(unsigned id, void **out);
  virtual void AddRef();
  virtual void Release();
  W7B_4_007B2340(a) W7B_4_007B2340(b) W7B_16_007B2340(c) virtual void x27(); virtual void x28(); virtual void x29(); virtual void x30(); virtual void x31_007B2340();
  virtual void Reg(unsigned id, void *fn, int d);
  W7B_16_007B2340(d) W7B_16_007B2340(e) virtual void f65_007B2340(); virtual void f66_007B2340(); virtual void f67_007B2340();
  virtual void SetFlags(unsigned f, unsigned m);
  W7B_16_007B2340(g) virtual void h85_007B2340();
  virtual void Attach(int d);
};
bool FUN_007b2340_007B2340(int a, int b, W7B2340_007B2340 *o, int d)
{
    o->SetFlags(0x8000, 0);
    W7B2340_007B2340 *q;
    if (o->QI(0x8810, (void **)&q)) {
        o->Attach(d);
        q->Release();
    }
    o->Reg(0x22ba0121, (void *)FUN_007b2340_007B2340, d);
    return true;
}
#pragma code_seg()




