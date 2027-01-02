struct Pt_0082B690 { int x, y; };
struct Rect_0082B690 { int l, t, r, b; void Offset(int dx, int dy) { l += dx; r += dx; t += dy; b += dy; } };
struct Dev_0082B690 {
  virtual void a0_0082B690(); virtual void a1_0082B690(); virtual void a2(); virtual void V0c(); virtual void b0_0082B690(); virtual void V14(int f);
  virtual void b2_0082B690(); virtual void b3_0082B690(); virtual void c0_0082B690(); virtual void V24();
  virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
  virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
  virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
  virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
  virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70(); virtual void vfn_0x74();
  virtual void vfn_0x78(); virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84();
  virtual void vfn_0x88(); virtual void vfn_0x8c(); virtual void vfn_0x90(); virtual void vfn_0x94();
  virtual void V98(void *src, Rect_0082B690 *dst, const Rect_0082B690 *srcr);
  virtual void m3_0082B690(); virtual void Va0();
};
struct B0_0082B690 { virtual void x0(); char pad_u1[8]; };
struct B2_0082B690 { virtual void y0_0082B690(); virtual void y1(); virtual void y2(); virtual void y3_0082B690(); virtual void y4_0082B690(); virtual void y5_0082B690(); virtual void y6_0082B690(); virtual void y7_0082B690(); virtual void y8_0082B690();
  virtual void Use(void *src); };
struct C : B0_0082B690, B2_0082B690 { Dev_0082B690 *d; bool Blit(void *src, const Pt_0082B690 *pt, const Rect_0082B690 *rc, int fx); };
#pragma code_seg(".text$0082B690")
bool C::Blit(void *src, const Pt_0082B690 *pt, const Rect_0082B690 *rc, int fx)
{
    d->V0c();
    if (fx) d->V14(fx);
    Use(src);
    Rect_0082B690 r = *rc;
    int dx = pt->x - r.l, dy = pt->y - r.t;
    r.l += dx; r.r += dx; r.t += dy; r.b += dy;
    d->V98(src, &r, rc);
    d->V24();
    d->Va0();
    return true;
}
#pragma code_seg()
