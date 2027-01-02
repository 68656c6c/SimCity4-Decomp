void RZSTLFree(void *block);
struct O {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10();
  virtual O *v5(); virtual int v6(); virtual int v7(); virtual O *v8();
  virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
  virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
  virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
  virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
  virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
  virtual void d(); virtual void e(); virtual void f(); virtual void vfn_0x80();
  virtual void vfn_0x84();
  virtual O *v34();
};
extern O *DAT_00b43c94_005DC790;
struct Vec3_005DC790 { char *b; char *e; char *c; void F00407FA0_005DC790(int first, int last, char *a); Vec3_005DC790(int f, int l) { char al; b = 0; e = 0; c = 0; F00407FA0_005DC790(f, l, &al); } };
extern "C" char g5dc_vt_005DC790[];
struct Str_005DC790 {
  void* vt;
  Vec3_005DC790 v; int x;
  Str_005DC790(int f, int n) : v(f, f + n) { vt = g5dc_vt_005DC790; x = 0; }
  ~Str_005DC790() { vt = g5dc_vt_005DC790; if (v.b) RZSTLFree(v.b); }
};
void FUN_00919738_005DC790(Str_005DC790 *a, Str_005DC790 *b, Str_005DC790 *c);
void FUN_005dc400_005DC790(Str_005DC790 *s, int a, int b, int c);
#pragma code_seg(".text$005DC790")
void SC4CreateSavePathForCity(int a1, int a2, int a3)
{
    O *p = DAT_00b43c94_005DC790->v34();
    O *q = p->v8();
    O *r = p->v5();
    Str_005DC790 s1(r->v6(), r->v7());
    O *r2 = q->v5();
    Str_005DC790 s2(r2->v6(), r2->v7());
    FUN_00919738_005DC790(&s1, &s2, &s1);
    FUN_005dc400_005DC790(&s1, a1, a2, a3);
}
#pragma code_seg()


