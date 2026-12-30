class cIOccupant_006CDFA0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual int GetType();                  // +0x14
	virtual void GetCell(int &x, int &z);   // +0x18
};

class cFinder_006CDFA0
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
	virtual void Find(int type, int x, int z);   // +0x38

	void Find(cIOccupant_006CDFA0 *occupant);
};

#pragma code_seg(".text$006CDFA0")
void cFinder_006CDFA0::Find(cIOccupant_006CDFA0 *occupant)
{
	int x, z;
	int type = occupant->GetType();
	occupant->GetCell(x, z);
	Find(type, x, z);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_006CDFA0_M.cpp
// replaces-volatile: reference parameters in the reused parameter slot
