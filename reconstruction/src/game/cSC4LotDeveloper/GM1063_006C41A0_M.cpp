#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct X19 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void F3(); };
struct Occ19 { virtual void vfn_0x00(); virtual void AddRef(); virtual void vfn_0x08(); virtual X19* Get3(); virtual void vfn_0x10(); virtual void F5(int n); };
struct Base19 { virtual char QI(unsigned iid, Occ19** out); virtual void vfn_0x04(); virtual void Release(); };
struct Obj19 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void GetXZ(int* x, int* z); };
struct Mgr19 { V16 V16 V1 virtual char Get(Base19** out, int x, int z, unsigned t); };
struct COM19 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual char Create(unsigned clsid, unsigned iid, Occ19** out); };
extern "C" COM19* __cdecl GZCOM19();
extern "C" void* __cdecl New19(unsigned n);
struct Occ19C { Occ19* Ctor(); };
struct Dev19 { char p[0x28]; Mgr19* m; bool GetLotBaseTextureOccupant(Obj19* o, Occ19** out, bool create); };
#pragma code_seg(".text$006C41A0")
bool Dev19::GetLotBaseTextureOccupant(Obj19* o, Occ19** out, bool create)
{
	*out = 0;
	int x, z;
	o->GetXZ(&x, &z);
	Base19* b;
	if (m->Get(&b, x, z, 0x497f6d9d)) {
		if (b->QI(0x97f6d98, out)) {
			(*out)->F5(2);
			b->Release();
		}
	} else if (create) {
		COM19* c = GZCOM19();
		if (!c->Create(0xc97f987c, 0x97f6d98, out)) {
			void* mem = New19(0x60);
			Occ19* p = mem ? ((Occ19C*)mem)->Ctor() : 0;
			*out = p;
			p->AddRef();
		}
		(*out)->Get3()->F3();
		(*out)->F5(2);
	}
	return *out != 0;
}
#pragma code_seg()




