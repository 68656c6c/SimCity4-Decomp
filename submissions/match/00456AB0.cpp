#include <list>

class cListItem_00456AB0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual void vfn_0x30();
	virtual void vfn_0x34();
	virtual void vfn_0x38();
	virtual void vfn_0x3c();
	virtual void vfn_0x40();
	virtual void vfn_0x44();
	virtual void vfn_0x48();
	virtual void vfn_0x4c();
	virtual void vfn_0x50();
	virtual void vfn_0x54();
	virtual void vfn_0x58();
	virtual void vfn_0x5c();
	virtual void vfn_0x60();
	virtual void vfn_0x64();
	virtual void vfn_0x68();
	virtual void vfn_0x6c();
	virtual ~cListItem_00456AB0();   // +0x70
};

typedef std::list<cListItem_00456AB0> tItemList_00456AB0;

class cOwner_00456AB0
{
public:
	tItemList_00456AB0::iterator Erase(tItemList_00456AB0::iterator position);

private:
	tItemList_00456AB0 items;
};

#pragma code_seg(".text$00456AB0")
tItemList_00456AB0::iterator cOwner_00456AB0::Erase(tItemList_00456AB0::iterator position)
{
	return items.erase(position);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_00456AB0_M.cpp
// replaces-volatile: std::list erase of a class with a virtual destructor
