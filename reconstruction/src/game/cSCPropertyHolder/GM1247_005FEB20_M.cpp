#include <vector>
#include <algorithm>

struct sProperty_005FEB20
{
	unsigned int key;
	int value;

	sProperty_005FEB20() : value(0) {}
};

struct sPropertyLess_005FEB20
{
	bool operator()(const sProperty_005FEB20 &a, const sProperty_005FEB20 &b) const { return a.key < b.key; }
};

typedef std::vector<sProperty_005FEB20> tPropertyList_005FEB20;

class cSCPropertyHolder_005FEB20
{
public:
	bool HasProperty(unsigned int key);

private:
	char pad_0x00[0x08];
	tPropertyList_005FEB20 properties;   // +0x08, sorted by key
};

#pragma code_seg(".text$005FEB20")
bool cSCPropertyHolder_005FEB20::HasProperty(unsigned int key)
{
	sProperty_005FEB20 wanted;
	wanted.key = key;
	sPropertyLess_005FEB20 less;
	tPropertyList_005FEB20::iterator it = std::lower_bound(properties.begin(), properties.end(), wanted, less);
	if (it != properties.end() && it->key == key)
		return true;
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
