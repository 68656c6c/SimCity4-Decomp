#include <vector>
#include <map>

class cIProperties_00711A70;
class cIOccupant_00711A70
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual cIProperties_00711A70 *GetProperties();   // +0x0c
};

bool GetIDList_00711A70(cIProperties_00711A70 *properties, unsigned propertyID, std::vector<unsigned> &ids);

struct tCountTable_00711A70   // 0x1c bytes
{
	std::map<unsigned, unsigned> counts;
	int unknown[4];
};

class cCounter_00711A70
{
public:
	unsigned GetLargestCount(cIOccupant_00711A70 *occupant, unsigned key);

private:
	char pad_0x00[0x70];
	std::vector<tCountTable_00711A70> tables;   // +0x70
};

#pragma code_seg(".text$00711A70")
unsigned cCounter_00711A70::GetLargestCount(cIOccupant_00711A70 *occupant, unsigned key)
{
	std::vector<unsigned> ids;
	if (!GetIDList_00711A70(occupant->GetProperties(), 0x2A4F9C74, ids))
		return 0;

	int idCount = ids.size();
	unsigned largest = 0;
	for (int i = 0; i < idCount; ++i)
	{
		if (ids[i] < tables.size())
		{
			std::map<unsigned, unsigned> &counts = tables[ids[i]].counts;
			std::map<unsigned, unsigned>::iterator it = counts.find(key);
			if (it != counts.end() && it->second > largest)
				largest = it->second;
		}
	}
	return largest;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4TrafficSimulator/GM1579_00711A70_MU.cpp
// replaces-volatile: std::vector and std::map with their own iterators
