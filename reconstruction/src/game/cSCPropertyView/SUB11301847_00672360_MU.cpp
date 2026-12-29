//@@block 00672360
struct Rd_00672360{
virtual void d0_00672360(){}
virtual void d1_00672360(){}
virtual void d2_00672360(){}
virtual void d3_00672360(){}
virtual void d4_00672360(){}
virtual int vfn_0x14();
};
void FUN_0090cf63_00672360(void*);
struct Sb_00672360 { char *buf; int a, b; Sb_00672360(int, int, int, int *); ~Sb_00672360() { if (buf) FUN_0090cf63_00672360(buf); } };
struct Sd_00672360 : Sb_00672360 { virtual void v0_00672360(){} int z; Sd_00672360(int p, int *q) : Sb_00672360(p, 0, -1, q) { z = 0; } ~Sd_00672360() { } void F1(); void F2(); };
struct Mp_00672360 { int *Find(Sd_00672360 *); int *At(Sd_00672360 *); };
extern Mp_00672360 DAT_00b46918_00672360;
int FUN_0090fe93_00672360(int);
#pragma code_seg(".text$00672360")
void FUN_00672360_00672360(int p, Rd_00672360 *r)
{
  Sd_00672360 s(p ? p + 4 : 0, &p);
  int k = FUN_0090fe93_00672360(r->vfn_0x14());
  s.F1();
  s.F2();
  if (DAT_00b46918_00672360.Find(&s) != *(int **)&DAT_00b46918_00672360 && *DAT_00b46918_00672360.At(&s) == k)
    return;
  *DAT_00b46918_00672360.At(&s) = k;
}




// submitted: wave2-b; model claude-opus-5-5
