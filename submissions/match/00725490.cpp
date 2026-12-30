#include <vector>

class __declspec(novtable) cISimGrid_00725490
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

class cISerializable_00725490
{
public:
	virtual void SerialMethod();
};

class cSimGrid_00725490 : public cISimGrid_00725490, public cISerializable_00725490   // 0x44 bytes
{
public:
	cSimGrid_00725490(unsigned newClassID) : initialized(false), refCount(0), classID(newClassID), f18(0) {}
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

struct tGridPtr_00725490
{
	tGridPtr_00725490 &operator=(cSimGrid_00725490 *other)
	{
		cSimGrid_00725490 *old = object;
		if (other != old)
		{
			if (other)
				other->AddRef();
			object = other;
			if (old)
				old->Release();
		}
		return *this;
	}
	cSimGrid_00725490 *operator->() const { return object; }
	cSimGrid_00725490 *object;
};

class cIMessageServer_00725490
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void AddNotification(void *target, unsigned message);   // +0x14
};

extern cIMessageServer_00725490 *gMessageServer_00725490;   // 0x00B43CCC

class cSC4WaterPathFinder_00725490
{
public:
	bool Init();

private:
	int unknown00;
	bool initialized;          // +0x04
	char pad_0x05[0x303f];
	tGridPtr_00725490 grid;           // +0x3044
};

#pragma code_seg(".text$00725490")
bool cSC4WaterPathFinder_00725490::Init()
{
	if (!initialized)
	{
		grid = new cSimGrid_00725490(0x49b9e602);
		grid->Init();
		grid->SetCellSize(1);
		grid->SetID(0xcbdf6bf8);
		gMessageServer_00725490->AddNotification(this, 0x26d31ec1);
		gMessageServer_00725490->AddNotification(this, 0x278e6003);
		gMessageServer_00725490->AddNotification(this, 0x678e6e3a);
		gMessageServer_00725490->AddNotification(this, 0x6a3b0afd);
		gMessageServer_00725490->AddNotification(this, 0x99ef1142);
		gMessageServer_00725490->AddNotification(this, 0x99ef1143);
		initialized = true;
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4WaterPathFinder/GM1210_00725490_M.cpp
// replaces-volatile: new of a class with two real base classes
