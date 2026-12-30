class cINetworkOccupant_00653C00
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void Release();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c();
	virtual unsigned int GetNetworkFlags();   // +0x30
};

class cIOccupant_00653C00
{
public:
	virtual bool QueryInterface(unsigned int id, void **out);
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual unsigned int GetGroup();    // +0x18
	virtual unsigned int GetType();     // +0x1c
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
	virtual bool IsInGroup(unsigned int group);   // +0x58
};

bool IsSubwayBuilding_00653C00(cIOccupant_00653C00 *occupant);   // 0x00653B80

class cSC4SubwayOccupantFilter_00653C00
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual bool IsGroupIncluded(unsigned int group);   // +0x14

	bool IsOccupantIncluded(cIOccupant_00653C00 *occupant);
};

#pragma code_seg(".text$00653C00")
bool cSC4SubwayOccupantFilter_00653C00::IsOccupantIncluded(cIOccupant_00653C00 *occupant)
{
	cINetworkOccupant_00653C00 *network;
	if (occupant->QueryInterface(0xa821ef94, (void **)&network))
	{
		bool included = (network->GetNetworkFlags() & 0x1f4f) != 0;
		network->Release();
		if (included)
			return true;
	}
	cINetworkOccupant_00653C00 *other;
	if (occupant->QueryInterface(0xca15ed6b, (void **)&other))
	{
		other->Release();
		return true;
	}
	if (IsSubwayBuilding_00653C00(occupant))
		return true;
	if (occupant->GetType() == 0xc7cc75f1)
	{
		if (occupant->IsInGroup(0x4217))
			return true;
		if (occupant->IsInGroup(0x4208))
			return true;
	}
	return IsGroupIncluded(occupant->GetGroup());
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4SubwayOccupantFilter/GM201_00653C00_M.cpp
// replaces-volatile: out parameter in the reused parameter slot
