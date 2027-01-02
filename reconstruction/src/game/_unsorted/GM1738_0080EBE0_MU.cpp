struct G170A_Ev_0080EBE0 { virtual void a0_0080EBE0(); virtual void b0_0080EBE0(); virtual void b1_0080EBE0(); virtual void b2_0080EBE0(); virtual void b3_0080EBE0(); virtual void b4_0080EBE0(); virtual void b5_0080EBE0(); virtual void b6_0080EBE0(); virtual void b7_0080EBE0(); virtual void b8_0080EBE0(); virtual void b9_0080EBE0(); virtual void b10_0080EBE0(); virtual void b11_0080EBE0(); virtual void b12_0080EBE0(); virtual void b13_0080EBE0(); virtual long long Get(); };
struct G170A_Svc_0080EBE0 { virtual void a0_0080EBE0(); virtual void AddRef(); virtual void Release(); virtual void b0_0080EBE0(); virtual void b1_0080EBE0(); virtual void b2_0080EBE0(); virtual void b3_0080EBE0(); virtual void b4_0080EBE0(); virtual void b5_0080EBE0(); virtual void b6_0080EBE0(); virtual void b7_0080EBE0(); virtual void b8_0080EBE0(); virtual void b9_0080EBE0(); virtual void b10_0080EBE0(); virtual void b11_0080EBE0(); virtual void b12_0080EBE0(); virtual void b13_0080EBE0(); virtual void b14_0080EBE0(); virtual void b15_0080EBE0(); virtual void b16_0080EBE0(); virtual void b17_0080EBE0(); virtual void b18_0080EBE0(); virtual void b19_0080EBE0(); virtual void b20_0080EBE0(); virtual void b21_0080EBE0(); virtual void b22_0080EBE0(); virtual void b23_0080EBE0(); virtual void b24_0080EBE0(); virtual G170A_Ev_0080EBE0 *QI(unsigned id); };
extern G170A_Svc_0080EBE0 *DAT_00b43d64_0080EBE0;
#include "cRZAutoRefCount.h"
struct G170A_Obj_0080EBE0 {
  char unknown_0x00[0x80]; long long base; float rate; char unknown_0x8c[0x18]; cRZAutoRefCount<G170A_Svc_0080EBE0> svc;
  long long GetCurrentMonthlyIncome();
};
#pragma code_seg(".text$0080EBE0")
long long G170A_Obj_0080EBE0::GetCurrentMonthlyIncome()
{
    if (!svc) svc = DAT_00b43d64_0080EBE0;
    if (!svc) return base;
    G170A_Ev_0080EBE0 *e = svc->QI(0x6a42a8f5);
    float d;
    if (e) d = (double)e->Get() * rate; else d = 0.0f;
    return (long long)d + base;
}
#pragma code_seg()
