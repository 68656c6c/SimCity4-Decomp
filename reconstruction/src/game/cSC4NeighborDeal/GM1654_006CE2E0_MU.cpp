//@@block 006CE2E0
struct G291R_006CE2E0 {
  virtual void vfn_0x0();
  virtual void vfn_0x4();
  virtual void vfn_0x8();
  virtual void vfn_0xc();
  virtual void G2(int *a, int *b);
  virtual void vfn_0x14();
  virtual void G1(int *a, int *b);
  virtual void vfn_0x1c();
  virtual int V20();
  virtual void vfn_0x24();
  virtual int V28();
  virtual void vfn_0x2c();
  virtual int V30();
  virtual void vfn_0x34();
  virtual void vfn_0x38();
  virtual void vfn_0x3c();
  virtual int V40();
  virtual void vfn_0x44();
  virtual void vfn_0x48();
  virtual void vfn_0x4c();
  virtual int V50();
  virtual void vfn_0x54();
  virtual long long V58();
  virtual void vfn_0x5c();
  virtual void S60(void *o);
  virtual void vfn_0x64();
  virtual void S68(void *o);
  virtual void vfn_0x6c();
  virtual void S70(void *o);
  virtual void vfn_0x74();
  virtual void S78(void *o);
  virtual void vfn_0x7c();
  virtual void vfn_0x80();
  virtual void vfn_0x84();
  virtual void vfn_0x88();
  virtual void vfn_0x8c();
  virtual int V90();
};
struct G291S_006CE2E0 { int a, b; void *Get_0091297E(); };
struct G291T_006CE2E0 { int a, b; void Init_00913177(); void Done_009128BF(); };
struct G291W_006CE2E0 { void Set_009B2C1C(void *p); };
struct G291D_006CE2E0 { char pad_0xad[0x20]; int f20; int f24; int f28; int f2c; int f30; int f34; int f38; int pad3c; int f40; int pad44; int f48; int pad4c; long long f50; G291W_006CE2E0 w58; char padx[7]; G291W_006CE2E0 w60; char pady[7]; G291W_006CE2E0 w68; char padz[7]; G291W_006CE2E0 w70; char padw[7]; int f78;
  void Copy(G291R_006CE2E0 *r); };
#pragma code_seg(".text$006CE2E0")
void G291D_006CE2E0::Copy(G291R_006CE2E0 *r)
{
    struct { G291T_006CE2E0 t; G291S_006CE2E0 s; } L;
    f34 = r->V28();
    f48 = r->V50();
    f50 = r->V58();
    G291R_006CE2E0 * c_26 = r;
    f20 = c_26->V20();
    f78 = r->V90();
    f38 = r->V40();
    f40 = r->V30();
    f48 = r->V50();
    L.t.Init_00913177();
    r->S60(&L.s);
    w58.Set_009B2C1C(L.s.Get_0091297E());
    r->S68(&L.s);
    w60.Set_009B2C1C(L.s.Get_0091297E());
    r->S70(&L.s);
    w68.Set_009B2C1C(L.s.Get_0091297E());
    r->S78(&L.s);
    w70.Set_009B2C1C(L.s.Get_0091297E());
    r->G1(&f24, &f28);
    r->G2(&f2c, &f30);
    L.t.Done_009128BF();
}
#pragma code_seg()


