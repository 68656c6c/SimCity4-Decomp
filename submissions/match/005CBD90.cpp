#include <vector>

class cSequence_005CBD90
{
public:
	bool GetNext(int &value);

private:
	char state;                // 2 when finished
	bool generated;            // +0x01
	std::vector<int> values;   // +0x04
	int count;                 // +0x10
	int position;              // +0x14
	int current;               // +0x18
	int step;                  // +0x1c
};

#pragma code_seg(".text$005CBD90")
bool cSequence_005CBD90::GetNext(int &value)
{
	if (state == 2)
		return false;
	if (!generated)
	{
		if (position < (int)values.size())
		{
			value = values[position++];
			return true;
		}
	}
	else if (position < count)
	{
		current = (current + step) % count;
		++position;
		value = current;
		return true;
	}
	state = 2;
	return false;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/std/PRM_005CBD90_MU.cpp
// replaces-volatile: std::vector size() and operator[]
