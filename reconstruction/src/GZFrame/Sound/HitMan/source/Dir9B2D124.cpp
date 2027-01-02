// flags: o1
// cCOMDirector9B2D3D2F::PreAppInit (0x936090); the other methods live in the
// director's own file.
#include "GZCOMDirectorSupport.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

struct cIResMan124 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0;
	virtual void Add(uint32_t type, uint32_t group, uint32_t flag) = 0;   // +0x4c
};
struct cResPtrU
{
	cResPtrU();    // 0x004496C0
	~cResPtrU();   // 0x004495C0
	cIResMan124 *p;
};
struct cIFinder124 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0;
	virtual void Set(cIGZUnknown *u) = 0;   // +0x3c
};
struct cFinderPtr
{
	cFinderPtr();    // 0x004EDFD0
	~cFinderPtr();   // 0x004EDF00
	cIFinder124 *p;
};

class cCOMDirector9B2D3D2F : public cRZCOMDllDirector
{
public:
	virtual bool PreAppInit();       // 0x00936090
};

#pragma code_seg(".text$00936090")
bool cCOMDirector9B2D3D2F::PreAppInit()
{
	cResPtrU res;
	res.p->Add(0x5B945038, 0xDB9A4F83, 0);
	res.p->Add(0x5B945038, 0xA3CD96CF, 0);
	res.p->Add(0x5B945038, 0x7B1ACFCD, 0);
	res.p->Add(0x5B945038, 0xEBFEE345, 0);
	cFinderPtr finder;
	cIGZUnknown *u = 0;
	::GZCOM()->GetClassObject(0x2B2EB869, 0x3AF9866F, (void **)&u);
	finder.p->Set(u);
	if (u)
		u->Release();
	return true;
}
#pragma code_seg()
