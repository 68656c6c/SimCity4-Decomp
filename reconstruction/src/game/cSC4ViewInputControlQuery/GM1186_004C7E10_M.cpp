struct Mgr {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
  virtual void d(); virtual void e(); virtual void vfn_0x68();
  virtual char f27(int, void *);
};
extern Mgr *DAT_00b43da4;
extern void *PTR_FUN_00a80810;
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
extern char FUN_004c3ca0(int, int, int);
struct O {
  void *vt;
  unsigned char *b, *e, *c;
  void *x10;
  int pad[5];
  int f28, f2c, pad2, f34;
  int tail[2];
};
#pragma code_seg(".text$004C7E10")
char FUN_004c7e10(int p1, int p2, char p3, int p4)
{
    if (p3)
    {
        O o;
        o.b = 0;
        o.e = 0;
        o.c = 0;
        unsigned char *nb = (unsigned char *)RZSTLAlloc(8);
        o.b = nb;
        o.e = nb;
        o.c = nb + 8;
        *nb = 0;
        o.vt = &PTR_FUN_00a80810;
        o.x10 = 0;
        o.f28 = 0;
        o.f2c = 0;
        o.f34 = 0;
        unsigned char *q = (unsigned char *)RZSTLAlloc(8);
        *q = 0;
        if (DAT_00b43da4->f27(p4, &o))
        {
            char r = FUN_004c3ca0(p1, p2, o.f28);
            RZSTLFree(q);
            unsigned char *t = o.b;
            o.vt = &PTR_FUN_00a80810;
            if (t)
            {
                RZSTLFree(t);
            }
            return r;
        }
        RZSTLFree(q);
        unsigned char *t = o.b;
        o.vt = &PTR_FUN_00a80810;
        if (t != 0)
        {
            RZSTLFree(t);
        }
        return 0;
    }
    else
    {
        return 1;
    }
}
#pragma code_seg()



