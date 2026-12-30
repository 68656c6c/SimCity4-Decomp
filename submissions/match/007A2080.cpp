#include <vector>

class __declspec(novtable) cISimGrid_007A2080
{
public:
	virtual bool QueryInterface(unsigned id, void **out);
	virtual unsigned AddRef();
	virtual unsigned Release();
	virtual bool Init();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void SetID(unsigned id);        // +0x18
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void SetCellSize(int size);     // +0x24
};

class cISerializable_007A2080
{
public:
	virtual void SerialMethod();
};

class cSimGrid_007A2080 : public cISimGrid_007A2080, public cISerializable_007A2080   // 0x44 bytes
{
public:
	cSimGrid_007A2080(unsigned newClassID) : initialized(false), refCount(0), classID(newClassID), f18(0) {}
	virtual unsigned AddRef();
	virtual void SerialMethod();

private:
	bool initialized;          // +0x08
	int refCount;              // +0x0c
	unsigned classID;          // +0x10
	int f14;
	int f18;
	int unknown1c[7];
	std::vector<int> cells;    // +0x38
};

class cIOccupancySimulator_007A2080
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
	virtual int vfn_0x38();
	virtual int vfn_0x3c();
};

int GetFirstColor_007A2080(int value);    // 0x0079DDE0
int GetSecondColor_007A2080(int value);   // 0x0079DDF0
void FillGrid1_007A2080(cSimGrid_007A2080 *grid, int source, int (*convert)(int), int param);   // 0x0068C270
void FillGrid2_007A2080(cSimGrid_007A2080 *grid, int source, int (*convert)(int), int param);   // 0x006B4710

class cSC4WinMapView_007A2080
{
public:
	void UpdateOccupancyMap(cIOccupancySimulator_007A2080 *simulator);

private:
	char pad_0x000[0x9b8];
	cSimGrid_007A2080 *grid;   // +0x9b8
};

#pragma code_seg(".text$007A2080")
void cSC4WinMapView_007A2080::UpdateOccupancyMap(cIOccupancySimulator_007A2080 *simulator)
{
	if (grid == 0)
	{
		grid = new cSimGrid_007A2080(0x49b9e605);
		grid->AddRef();
		grid->Init();
		grid->SetCellSize(1);
		grid->SetID(0x89d5c471);
	}
	int first = simulator->vfn_0x3c();
	int second = simulator->vfn_0x38();
	FillGrid1_007A2080(grid, first, GetFirstColor_007A2080, 0);
	FillGrid2_007A2080(grid, second, GetSecondColor_007A2080, 0);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4WinMapView/GM944_007A2080_M.cpp
// replaces-volatile: new of a class with two real base classes
