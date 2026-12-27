// flags: o1
// cGZWinCtrlMgr_00997C44::RegisterCtrlCreator (class tables, slot 24)
#include <list>
#include "gzcom.h"

class cIGZCtrlCreator_00997C44 : public cIGZUnknown
{
public:
	virtual bool vfn_0x0c_00997C44() = 0;
	virtual bool Init() = 0;   // +0x10 (name inferred)
};

class cIGZWinCtrlMgr_00997C44
{
public:
	virtual void vfn_0x00_00997C44();	virtual void vfn_0x04_00997C44();	virtual void vfn_0x08_00997C44();	virtual void vfn_0x0c_00997C44();
	virtual void vfn_0x10_00997C44();	virtual void vfn_0x14_00997C44();	virtual void vfn_0x18_00997C44();	virtual void vfn_0x1c_00997C44();
	virtual void vfn_0x20_00997C44();	virtual void vfn_0x24_00997C44();	virtual void vfn_0x28_00997C44();	virtual void vfn_0x2c_00997C44();
	virtual void vfn_0x30_00997C44();	virtual void vfn_0x34_00997C44();	virtual void vfn_0x38_00997C44();	virtual void vfn_0x3c_00997C44();
	virtual void vfn_0x40_00997C44();	virtual void vfn_0x44_00997C44();	virtual void vfn_0x48_00997C44();	virtual void vfn_0x4c_00997C44();
	virtual void vfn_0x50_00997C44();	virtual void vfn_0x54_00997C44();	virtual void vfn_0x58_00997C44();	virtual void vfn_0x5c_00997C44();
	virtual bool RegisterCtrlCreator(cIGZCtrlCreator_00997C44 *creator);     // +0x60
	virtual bool RemoveCtrlCreator_00997C44(cIGZCtrlCreator_00997C44 *creator);   // +0x64 (name inferred)
};

class cGZWinCtrlMgr_00997C44 : public cIGZWinCtrlMgr_00997C44
{
public:
	virtual bool RegisterCtrlCreator(cIGZCtrlCreator_00997C44 *creator);

private:
	char pad_0x04[0x74 - 4];   // TODO(layout): offsets from the interface at +0x1c
	std::list<cIGZCtrlCreator_00997C44 *> mCreators;   // +0x74
};

#pragma code_seg(".text$00997C44")
bool cGZWinCtrlMgr_00997C44::RegisterCtrlCreator(cIGZCtrlCreator_00997C44 *creator)
{
	if (!creator)
		return false;
	void *known = 0;
	if (!creator->QueryInterface(0xa2ed067f, &known))
		return false;
	RemoveCtrlCreator_00997C44(creator);
	if (!creator->Init())
		return false;
	mCreators.push_front(creator);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
