#include <vector>
#include <algorithm>

struct sProperty_0067C670
{
	unsigned int key;
	int value;

	sProperty_0067C670() : value(0) {}
};

struct sPropertyLess_0067C670
{
	bool operator()(const sProperty_0067C670 &a, const sProperty_0067C670 &b) const { return a.key < b.key; }
};

typedef std::vector<sProperty_0067C670> tPropertyList_0067C670;

class cOwner_0067C670
{
public:
	int GetValue(unsigned int key);

private:
	char pad_0x00[0x18];
	tPropertyList_0067C670 properties;   // +0x18, sorted by key
};

#pragma code_seg(".text$0067C670")
int cOwner_0067C670::GetValue(unsigned int key)
{
	sProperty_0067C670 wanted;
	wanted.key = key;
	sPropertyLess_0067C670 less;
	tPropertyList_0067C670::iterator it = std::lower_bound(properties.begin(), properties.end(), wanted, less);
	if (it != properties.end() && it->key == key)
		return it->value;
	return 0;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_0067C670_M.cpp
// replaces-volatile: std::lower_bound over a sorted vector, entry with a default constructor
