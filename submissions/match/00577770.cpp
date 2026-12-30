#include <vector>

struct sDisasterEntry_00577770
{
	int field_0x00, field_0x04, field_0x08, field_0x0c, field_0x10;
};

class cSC4DisasterLayer_00577770
{
public:
	bool GetPrevious(int *first, int *second, int *third);

private:
	void Show(sDisasterEntry_00577770 *entry);

	char pad_0x00[0xc8];
	int current;                              // +0xc8
	std::vector<sDisasterEntry_00577770> entries;    // +0xcc
};

#pragma code_seg(".text$00577770")
bool cSC4DisasterLayer_00577770::GetPrevious(int *first, int *second, int *third)
{
	int count = entries.size();
	if (count == 0)
		return false;
	if (current >= count)
		current = count - 1;
	sDisasterEntry_00577770 &entry = entries[current];
	Show(&entry);
	if (first)
		*first = entry.field_0x04;
	if (second)
		*second = entry.field_0x08;
	if (third)
		*third = entry.field_0x0c;
	if (--current < 0)
		current = count - 1;
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4DisasterLayer/PRM_00577770_M.cpp
// replaces-volatile: std::vector size() and operator[]
