#include <vector>
#include <algorithm>

struct sProperty_005FEBC0
{
	unsigned int key;
	int value;

	sProperty_005FEBC0() : value(0) {}
};

struct sPropertyLess_005FEBC0
{
	bool operator()(const sProperty_005FEBC0 &a, const sProperty_005FEBC0 &b) const { return a.key < b.key; }
};

typedef std::vector<sProperty_005FEBC0> tPropertyList_005FEBC0;

class cSCPropertyHolder_005FEBC0
{
public:
	bool RemoveProperty(unsigned int key, unsigned int unused);

private:
	char pad_0x00[0x08];
	tPropertyList_005FEBC0 properties;   // +0x08, sorted by key
};

#pragma code_seg(".text$005FEBC0")
bool cSCPropertyHolder_005FEBC0::RemoveProperty(unsigned int key, unsigned int)
{
	sProperty_005FEBC0 wanted;
	wanted.key = key;
	sPropertyLess_005FEBC0 less;
	tPropertyList_005FEBC0::iterator it = std::lower_bound(properties.begin(), properties.end(), wanted, less);
	if (it != properties.end() && it->key == key)
	{
		properties.erase(it);
		return true;
	}
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSCPropertyHolder/GM1302_005FEBC0_M.cpp
// replaces-volatile: std::lower_bound over a sorted vector, entry with a default constructor
