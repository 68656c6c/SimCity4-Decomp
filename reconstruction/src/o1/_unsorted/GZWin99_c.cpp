// flags: o1
// Message handlers (DoMessage overrides) of two GUI classes (offsets only).
#include "gzcom.h"

#define AT(t, o) ((t *)((char *)this + (o)))

struct Msg { uint32_t type; uint32_t a4; uint32_t pad8; uint32_t padc; uint32_t a10; };
struct PObj { char unknown_0x00[0x10]; uint32_t f10; };

// handler object with a slot at +0xC
struct Hnd { virtual void v0(); virtual void v1(); virtual void v2(); virtual bool m0c(Msg *m); };

struct OwnerG {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0; virtual void vfn_0x74() = 0;
	virtual void m78();
	virtual void m7c();
	virtual void m80(PObj *m);
	virtual void m84(uint32_t a);
};
#define OW ((OwnerG *)((char *)this - 8))
struct SubG
{
	char unknown_0x00[0x2b4];
	Hnd *p2b4;
	uint32_t pad2b8;
	uint32_t p2bc;
	bool DoMessageX(Msg &m);
	bool DoMessage(Msg &r);
};

#pragma code_seg(".text$009940AA")
bool SubG::DoMessage(Msg &r)
{
	Msg *m = &r;
	switch (m->type)
	{
	case 4:
		if (p2b4)
			return p2b4->m0c(m);
		break;
	case 0x2ac44c14:
		{
			PObj *po = (PObj *)m->a4;
			OwnerG *ow = OW;
			ow->m80(po);
			if (p2bc != po->f10)
			{
				p2bc = po->f10;
				ow->m7c();
			}
		}
		break;
	case 0x2ac44c1a:
		OW->m84(m->a4);
		break;
	case 0x2ac44c1b:
		OW->m78();
		break;
	}
	return DoMessageX(*m);
}
#pragma code_seg()
