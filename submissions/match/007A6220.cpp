#include <list>
#include <algorithm>

class cSC4WinMapView_007A6220
{
public:
	void RemoveValue(int value);

private:
	bool Update();   // 0x007A5610

	char pad_0x00[0x9c8];
	std::list<int> values;   // +0x9c8
};

#pragma code_seg(".text$007A6220")
void cSC4WinMapView_007A6220::RemoveValue(int value)
{
	std::list<int>::iterator it = std::find(values.begin(), values.end(), value);
	if (it != values.end())
	{
		values.erase(it);
		Update();
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4WinMapView/PRM_007A6220_M.cpp
// replaces-volatile: std::find and std::list erase
