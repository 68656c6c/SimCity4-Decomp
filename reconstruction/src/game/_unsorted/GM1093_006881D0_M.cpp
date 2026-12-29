//@@block 006881D0
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Pair { int a; int b; };
struct M { V1 V1 V1 virtual int GetType(); virtual unsigned Count(); V64 V16 V16 V4 V4 virtual Pair *Data(); };
struct Str { void *vt; char *b; char *e; char *c; int x; };
struct Var { int d[5]; void Ctor(); void Set(int a, int b); void Dtor(); };
void *__cdecl New_90CF54(unsigned n);
void __cdecl Del_90CF63(void *p);
void __cdecl GetStr_674140(int a, void *v, Str *s);
void __cdecl Line_66DF60(int x, int y, void *p, unsigned id, Str *s, int f);
extern char VT_00A80810;
struct S_006881D0 {
	V64 V4 virtual void SetFlag(unsigned f, int v);
	char pad_0x4[0xdc - 4];
	M m;
	char pad_0xe0[0xf0 - 0xe0];
	int mf0;
	char pad_0xad3[8];
	int mfc;
	char InitFlag();
	char InitBase();
	void AddBg();
	char Init();
};
#pragma code_seg(".text$006881D0")
char S_006881D0::Init()
{
	Str s;
	s.b = 0; s.e = 0; s.c = 0;
	s.b = (char *)New_90CF54(8);
	s.c = s.b + 8;
	s.e = s.b;
	*s.b = 0;
	void *vt = &VT_00A80810;
	s.vt = vt;
	s.x = 0;
	if (InitFlag()) {
		s.vt = vt;
		if (s.b) Del_90CF63(s.b);
		return 1;
	}
	SetFlag(0x800, 0);
	SetFlag(0x10000, 1);
	AddBg();
	M *pm = &m;
	__int64 y = 5;
	if (pm->GetType() == 9) {
		GetStr_674140(mfc, pm, &s);
		Line_66DF60(5, 5, this, 0x490e039a, &s, mf0);
	} else {
		for (unsigned i = 0; i < pm->Count(); i++) {
			Var v;
			v.Ctor();
			Pair *d = pm->Data();
			v.Set(d[i].a, d[i].b);
			GetStr_674140(mfc, &v, &s);
			Line_66DF60(5, (int)y, this, i + 0x490e039a, &s, mf0);
			y += 20;
			v.Dtor();
		}
	}
	char r = InitBase();
	s.vt = &VT_00A80810;
	if (s.b) Del_90CF63(s.b);
	return r;
}
#pragma code_seg()







