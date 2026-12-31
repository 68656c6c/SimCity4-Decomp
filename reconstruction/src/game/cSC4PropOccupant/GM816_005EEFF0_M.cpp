struct IDate {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14();
  virtual void Set(int, int, int);
  virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
  virtual void vfn_0x2c(); virtual void vfn_0x30();
  virtual int Year();
  virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
  virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
  virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
  virtual void vfn_0x68();
  virtual int Past(IDate *); virtual int After(IDate *);
  virtual void vfn_0x74(); virtual int Before(IDate *);
  virtual void vfn_0x7c(); virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual IDate *AddDays(int);
};
struct DBase { virtual void z(); int d4; };
struct GDate : DBase, IDate {
  int dc;
  void FUN_00913177();
  void FUN_009128bf();
};
struct TmpD { int v0; int d4; int v8; int dc; void FUN_00912e7b(IDate *); void FUN_009128bf(); };
struct PRange {
  int a; int b; GDate d1; GDate d2;
  __forceinline PRange *ctor() { d1.FUN_00913177(); d2.FUN_00913177(); return this; }
};
struct VSim {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual IDate *Date(); };
extern VSim *DAT_00b43d5c;
struct cPO {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
  virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
  virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
  virtual void vfn_0x50();
  virtual void Notify(int, unsigned char);
  char pad_u1[0x50];
  PRange *r;
  void SetSimulatorDateRange(unsigned a, unsigned b, unsigned char c, unsigned char d);
};
#pragma code_seg(".text$005EEFF0")
void cPO::SetSimulatorDateRange(unsigned a, unsigned b, unsigned char c, unsigned char d)
{
    if (a > 0)
    {
        if (r == 0)
        {
            PRange *m = (PRange *)operator new(0x28);
            PRange *q = m ? m->ctor() : 0;
            r = q;
        }
        r->a = a;
        unsigned one = 1;
        r->b = *(b < one ? &one : &b);
        IDate *now = DAT_00b43d5c->Date();
        r->d1.Set(c, d, now->Year());
        if (r->d1.Past(now))
            r->d1.Set(c, d, now->Year() + 1);
        TmpD tmp;
        tmp.FUN_00912e7b(r->d1.AddDays(r->b));
        GDate *d2 = &r->d2;
        d2->d4 = tmp.d4;
        d2->dc = tmp.dc;
        tmp.FUN_009128bf();
        c = 0;
        if (now->Before(&r->d1) && now->After(&r->d2))
            c = 1;
        Notify(2, c);
    }
    else
    {
        PRange *q = r;
        if (q)
        {
            q->d2.FUN_009128bf();
            q->d1.FUN_009128bf();
            operator delete(q);
            r = 0;
        }
    }
}
#pragma code_seg()


