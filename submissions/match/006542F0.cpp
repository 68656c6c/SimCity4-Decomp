class cIModelOwner_006542F0
{
public:
	virtual void OwnerMethod();

private:
	int unknown;
};

class cIModelManager_006542F0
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
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void Notify(cIModelOwner_006542F0 *owner, int event);   // +0x7c
};

extern cIModelManager_006542F0 *gModelManager_006542F0;   // 0x00B43DD0

class cOccupantBase_006542F0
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
	virtual void vfn_0x70();
	virtual void vfn_0x74();
	virtual void vfn_0x78();
	virtual void vfn_0x7c();
	virtual void vfn_0x80();
	virtual void vfn_0x84();
	virtual void vfn_0x88();
	virtual void vfn_0x8c();
	virtual void vfn_0x90();
	virtual void vfn_0x94();
	virtual void vfn_0x98();
	virtual void vfn_0x9c();
	virtual void vfn_0xa0();
	virtual void vfn_0xa4();
	virtual void GetBounds(char *minimum, char *maximum);   // +0xa8

protected:
	char pad_0x04[0x2b];
	unsigned char flags;   // +0x2f
	char pad_0x30[0x0c];
};

class cOccupant_006542F0 : public cOccupantBase_006542F0, public virtual cIModelOwner_006542F0
{
public:
	void CreateModel();

private:
	char pad_0x40[0x13c];
	bool modelCreated;    // +0x17c
	char pad_0x17d[3];
	char minimum[12];     // +0x180
	char maximum[12];     // +0x18c
};

#pragma code_seg(".text$006542F0")
void cOccupant_006542F0::CreateModel()
{
	if (!modelCreated)
	{
		modelCreated = true;
		GetBounds(minimum, maximum);
		if (flags & 2)
			gModelManager_006542F0->Notify(this, 3);
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4UndergroundConnectionOccupant/PRM_006542F0_M.cpp
// replaces-volatile: virtual base class conversion
