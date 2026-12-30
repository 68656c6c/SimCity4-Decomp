#include <list>
#include <map>

typedef std::map<unsigned int, std::list<int> > tHistoryMap_00476650;

class cSC4HistoryWarehouse_00476650
{
public:
	bool ClearHistory(unsigned int key);

private:
	char pad_0x00[0xc];
	tHistoryMap_00476650 histories;   // +0x0c
};

#pragma code_seg(".text$00476650")
bool cSC4HistoryWarehouse_00476650::ClearHistory(unsigned int key)
{
	tHistoryMap_00476650::iterator it = histories.find(key);
	if (it == histories.end())
		return false;
	it->second.clear();
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4HistoryWarehouse/GM1200_00476650_M.cpp
// replaces-volatile: std::map find and std::list clear
