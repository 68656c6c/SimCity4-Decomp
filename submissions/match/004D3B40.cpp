class cIReference_004D3B40
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void Release();
};

class cIOccupant_004D3B40
{
public:
	virtual bool QueryInterface(unsigned int id, void **out);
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
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void Visit(unsigned int id, void *callback, void *context);   // +0x80
};

bool HandleOccupant_004D3B40(unsigned int a, unsigned int b, int flag, void *context);   // 0x004D3A90
bool VisitOccupant_004D3B40(unsigned int a, unsigned int b, cIOccupant_004D3B40 *occupant, void *context);

#pragma code_seg(".text$004D3B40")
bool VisitOccupant_004D3B40(unsigned int a, unsigned int b, cIOccupant_004D3B40 *occupant, void *context)
{
	cIReference_004D3B40 *first;
	if (occupant->QueryInterface(0x231a1c57, (void **)&first))
	{
		first->Release();
		return true;
	}
	cIReference_004D3B40 *second;
	if (occupant->QueryInterface(0x8810, (void **)&second))
	{
		second->Release();
		return true;
	}
	if (!HandleOccupant_004D3B40(a, b, 1, context))
		occupant->Visit(0x22ba0121, (void *)VisitOccupant_004D3B40, context);
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4ViewInputControlQuery/GM201_004D3B40_M.cpp
// replaces-volatile: out parameter in the reused parameter slot
