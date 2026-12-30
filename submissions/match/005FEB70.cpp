#include <vector>
#include <algorithm>

struct sProperty_005FEB70
{
	unsigned int key;
	int value;

	sProperty_005FEB70() : value(0) {}
};

struct sPropertyLess_005FEB70
{
	bool operator()(const sProperty_005FEB70 &a, const sProperty_005FEB70 &b) const { return a.key < b.key; }
};

typedef std::vector<sProperty_005FEB70> tPropertyList_005FEB70;

class cSCPropertyHolder_005FEB70
{
public:
	int GetProperty(unsigned int key);

private:
	char pad_0x00[0x08];
	tPropertyList_005FEB70 properties;   // +0x08, sorted by key
};

#pragma code_seg(".text$005FEB70")
int cSCPropertyHolder_005FEB70::GetProperty(unsigned int key)
{
	sProperty_005FEB70 wanted;
	wanted.key = key;
	sPropertyLess_005FEB70 less;
	tPropertyList_005FEB70::iterator it = std::lower_bound(properties.begin(), properties.end(), wanted, less);
	if (it != properties.end() && it->key == key)
		return it->value;
	return 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSCPropertyHolder/GM1228_005FEB70_M.cpp
// replaces-volatile: std::lower_bound over a sorted vector, entry with a default constructor
