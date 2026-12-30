#include <vector>
#include <algorithm>

struct sProperty_0067C620
{
	unsigned int key;
	int value;

	sProperty_0067C620() : value(0) {}
};

struct sPropertyLess_0067C620
{
	bool operator()(const sProperty_0067C620 &a, const sProperty_0067C620 &b) const { return a.key < b.key; }
};

typedef std::vector<sProperty_0067C620> tPropertyList_0067C620;

class cOwner_0067C620
{
public:
	bool HasValue(unsigned int key);

private:
	char pad_0x00[0x18];
	tPropertyList_0067C620 properties;   // +0x18, sorted by key
};

#pragma code_seg(".text$0067C620")
bool cOwner_0067C620::HasValue(unsigned int key)
{
	sProperty_0067C620 wanted;
	wanted.key = key;
	sPropertyLess_0067C620 less;
	tPropertyList_0067C620::iterator it = std::lower_bound(properties.begin(), properties.end(), wanted, less);
	if (it != properties.end() && it->key == key)
		return true;
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/GM1233_0067C620_M.cpp
// replaces-volatile: std::lower_bound over a sorted vector, entry with a default constructor
