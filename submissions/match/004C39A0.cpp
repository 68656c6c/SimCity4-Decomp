class cINetworkOccupant_004C39A0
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
	virtual bool HasNetwork(int type);   // +0x58
};

class cIOccupant_004C39A0
{
public:
	virtual bool QueryInterface(unsigned int id, void **out);
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual unsigned int GetType();   // +0x1c
};

#pragma code_seg(".text$004C39A0")
bool __stdcall IsQueryable_004C39A0(cIOccupant_004C39A0 *occupant)
{
	unsigned int type = occupant->GetType();
	switch (type)
	{
	case 0x278128a0:
		return true;
	case 0xc772bf98:
	{
		cINetworkOccupant_004C39A0 *network;
		if (occupant->QueryInterface(0xa821ef94, (void **)&network))
		{
			bool result = false;
			if (network->HasNetwork(0) || network->HasNetwork(1) || network->HasNetwork(2) || network->HasNetwork(3)
				|| network->HasNetwork(6) || network->HasNetwork(7) || network->HasNetwork(8) || network->HasNetwork(9)
				|| network->HasNetwork(12) || network->HasNetwork(10) || network->HasNetwork(11))
				result = true;
			network->Release();
			return result;
		}
	}
	}
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4ViewInputControlQuery/GM201_004C39A0_M.cpp
// replaces-volatile: out parameter in the reused parameter slot
