struct Img836c {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual bool Lock(int); virtual void Unlock(int); virtual void vfn_0x20(); virtual int M24(); virtual int M28(); virtual void M2C(void *r);
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void *M3C(void *t);
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual void vfn_0x80(); virtual void vfn_0x84();
    virtual int M88(); virtual int M8C(); };
struct Fmt836c { int bpp; unsigned m[4]; };
struct Format836c { int d[5]; Format836c *Ctor_009312c0(void *p); };
struct Conv836c { char d[0x1008]; Conv836c *Ctor_00931fd0(void *a, void *b); };
void __cdecl Resample_007c10f0(int, int, int, int, int, int, int, int, void *, void *);
#pragma code_seg(".text$007C1500")
bool __cdecl Res836c(Img836c *a, Img836c *b)
{
	bool ok = false;
	if (b->Lock(0x8040)) {
		if (a->Lock(0x8040)) {
			int rb[4], ra[4], tmp[2];
			Fmt836c fmt;
			Format836c f;
			Conv836c c1, c2;
			b->M2C(rb);
			a->M2C(ra);
			fmt.bpp = 0x20; fmt.m[0] = 0xff000000; fmt.m[1] = 0xff0000; fmt.m[2] = 0xff00; fmt.m[3] = 0xff;
			f.Ctor_009312c0(a->M3C(tmp));
			c1.Ctor_00931fd0(&f, &fmt);
			f.Ctor_009312c0(b->M3C(tmp));
			c2.Ctor_00931fd0(&fmt, &f);
			Resample_007c10f0(a->M88(), a->M8C(), b->M88(), b->M8C(), a->M24(), a->M28(), b->M24(), b->M28(), &c1, &c2);
			ok = true;
			a->Unlock(0x8040);
		}
		b->Unlock(0x8040);
	}
	return ok;
}
#pragma code_seg()

