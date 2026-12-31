#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct O836l { virtual void v0(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void M48(int); };
struct M836l {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual O836l *M14(void *a, void *b, int c); virtual void vfn_0x18(); virtual void M1C(O836l *o); };
struct G836l { V16 V16 V4 V4 V4 V1 V1 V1 virtual M836l *MBC(); };
extern G836l *DAT_00b43cec;
struct Str836l { void *vptr; char *b, *e, *cap; int x; };
void *RZSTLAlloc(unsigned size);
void __cdecl Sprintf_0090f574(Str836l *s, const char *fmt, ...);
void RZSTLFree(void *block);
extern char PTR_FUN_00a80810[];
struct This836l {
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14();
	virtual void M18(char v);
	char pad_u1[8]; char fc[0x5b]; unsigned char f67; char pad_0x68[4]; O836l *f6c; char f70[4]; char *f74; char *f78; char pad_0x7c[8]; char f84;
	void Run();
};
__forceinline void Set836l(O836l *&f, O836l *p)
{
	O836l *old = f;
	if (p != old) {
		if (p) p->AddRef();
		f = p;
		if (old) old->Release();
	}
}
#pragma code_seg(".text$005F00B0")
void This836l::Run()
{
	char saved = f84;
	M836l *m = DAT_00b43cec->MBC();
	if (f6c) {
		f6c->M48(0);
		if (m) m->M1C(f6c);
		if (f6c) { O836l *t = f6c; f6c = 0; t->Release(); }
	}
	if (f74 != f78) {
		if (!f67) {
			Set836l(f6c, m->M14(fc, f70, 0));
		} else {
			Str836l s;
			s.b = 0; s.e = 0; s.cap = 0;
			char *p = (char *)RZSTLAlloc(8);
			s.b = p; s.e = p; s.cap = p + 8;
			*p = 0;
			s.vptr = PTR_FUN_00a80810;
			s.x = 0;
			Sprintf_0090f574(&s, "%s_%d", f74, f67);
			Set836l(f6c, m->M14(fc, &s, 0));
			s.vptr = PTR_FUN_00a80810;
			if (s.b) RZSTLFree(s.b);
		}
		M18(saved);
	}
}
#pragma code_seg()






