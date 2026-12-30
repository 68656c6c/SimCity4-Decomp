#include <vector>
#include <algorithm>

struct sProperty_005FEDA0
{
	unsigned int key;
	int value;

	sProperty_005FEDA0() : value(0) {}
};

struct sPropertyLess_005FEDA0
{
	bool operator()(const sProperty_005FEDA0 &a, const sProperty_005FEDA0 &b) const { return a.key < b.key; }
};

typedef std::vector<sProperty_005FEDA0> tPropertyList_005FEDA0;

class cIPropertyHolder_005FEDA0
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
	virtual int GetProperty(unsigned int key);   // +0x24
};

class cIParent_005FEDA0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual cIPropertyHolder_005FEDA0 *GetProperties();   // +0x1c
};

class cSCPropertyHolder_005FEDA0
{
public:
	int GetProperty(unsigned int key);

private:
	__forceinline int GetOwnProperty(unsigned int key)
	{
		sProperty_005FEDA0 wanted;
		wanted.key = key;
		sPropertyLess_005FEDA0 less;
		tPropertyList_005FEDA0::iterator it = std::lower_bound(properties.begin(), properties.end(), wanted, less);
		if (it != properties.end() && it->key == key)
			return it->value;
		return 0;
	}

	char pad_0x00[8];
	tPropertyList_005FEDA0 properties;   // +0x08, sorted by key
	int field_0x14;
	cIParent_005FEDA0 *parent;           // +0x18
};

#pragma code_seg(".text$005FEDA0")
int cSCPropertyHolder_005FEDA0::GetProperty(unsigned int key)
{
	int value = GetOwnProperty(key);
	if (value == 0)
	{
		cIParent_005FEDA0 *source = parent;
		if (source)
			return source->GetProperties()->GetProperty(key);
		return value;
	}
	return value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSCPropertyHolder/GM1597_005FEDA0_MU.cpp
// replaces-volatile: std::lower_bound over a sorted vector
