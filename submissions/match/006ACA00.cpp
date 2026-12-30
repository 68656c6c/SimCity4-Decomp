class cIPropertyHolder_006ACA00;

class cIOccupant_006ACA00
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual cIPropertyHolder_006ACA00 *GetProperties();   // +0x18
};

bool SetUintProperty_006ACA00(cIPropertyHolder_006ACA00 *holder, unsigned int id, unsigned int value);   // 0x005FE3C0

class cDispatchSource_006ACA00
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void GetVehicles(cIOccupant_006ACA00 *station, unsigned int &mask, unsigned int &base, unsigned int &count);   // +0x1c

	bool DispatchNext(cIOccupant_006ACA00 *station, unsigned int &vehicle);
};

#pragma code_seg(".text$006ACA00")
bool cDispatchSource_006ACA00::DispatchNext(cIOccupant_006ACA00 *station, unsigned int &vehicle)
{
	unsigned int base = 0;
	unsigned int mask;
	unsigned int count;
	GetVehicles(station, mask, base, count);

	for (int limit = 1; limit != 0; limit <<= 1)
		;   // empty loop in the original

	unsigned int index;
	unsigned int bit;   // stays unset when count is 0, as in the original
	if (vehicle > 0)
	{
		index = vehicle - base;
		if (index <= count)
			bit = 1 << index;
		else
			return false;
	}
	else
	{
		for (index = 0; index < count; ++index)
		{
			bit = 1 << index;
			if (mask & bit)
				break;
		}
	}
	unsigned int found = index + base;
	mask &= ~bit;
	SetUintProperty_006ACA00(station->GetProperties(), 0xcc0afddb, mask);
	vehicle = found;
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cBits/GM1147_006ACA00_M.cpp
// replaces-volatile: variable left unset like the original
