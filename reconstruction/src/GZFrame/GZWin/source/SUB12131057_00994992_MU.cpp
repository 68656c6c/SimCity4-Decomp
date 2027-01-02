// flags: o1
// Message handlers (DoMessage overrides) of two GUI classes (offsets only).
#include "gzcom.h"

struct Msg_00994992 { uint32_t type; uint32_t a4; uint32_t pad8; uint32_t padc; uint32_t a10; };

// handler object with a slot at +0xC
struct Hnd_00994992 { virtual void v0_00994992(); virtual void v1_00994992(); virtual void v2_00994992(); virtual bool m0c(Msg_00994992 *m); };

struct OwnerF_00994992 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0;
	virtual void m3c(uint32_t a);
	virtual void m40(uint32_t a);
};

struct SubF_00994992   // at +4 of the whole object: vtables 0x00AB7640, 0x00ADB7E0
{
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08();
	virtual bool DoMessage(Msg_00994992 &r) = 0;   // slot 3
	bool DoMessageX_00994992(Msg_00994992 &m);   // cGZWin::DoMessage (0x99CCF0)
};

struct WinF_00994992 : OwnerF_00994992, SubF_00994992
{
	char pad_0x08[0x140];
	Hnd_00994992 *p148;
	virtual bool DoMessage(Msg_00994992 &r);
};

#pragma code_seg(".text$00994992")
bool WinF_00994992::DoMessage(Msg_00994992 &r)
{
	switch (r.type) {
	case 4: {
		Hnd_00994992 *h = p148;
		if (h)
			return h->m0c(&r);
		break;
	}
	case 0x2ac44ed8:
		m3c(r.a4);
		break;
	case 0x2ac44ef0:
		m40(r.a4);
		break;
	}
	return DoMessageX_00994992(r);
}
#pragma code_seg()
