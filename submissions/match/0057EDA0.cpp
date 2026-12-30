#include <list>

struct sObject_0057EDA0
{
	char pad_0x00[0x40];
	int x, y;   // +0x40
};

struct sRect_0057EDA0
{
	int left, top, right, bottom;

	bool Contains(int x, int y) const { return x >= left && y >= top && x <= right && y <= bottom; }
};

class cSC4DisasterInstanceToxic_0057EDA0
{
public:
	int CountInside(const sRect_0057EDA0 &area);

private:
	char pad_0x00[0x3c];
	std::list<sObject_0057EDA0 *> objects;   // +0x3c
};

#pragma code_seg(".text$0057EDA0")
int cSC4DisasterInstanceToxic_0057EDA0::CountInside(const sRect_0057EDA0 &area)
{
	if (objects.empty())
		return 0;
	int count = 0;
	std::list<sObject_0057EDA0 *>::iterator it = objects.begin();
	std::list<sObject_0057EDA0 *>::iterator end = objects.end();
	while (it != end)
	{
		sObject_0057EDA0 *object = *it++;
		if (area.Contains(object->x, object->y))
			++count;
	}
	return count;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4DisasterInstanceToxic/PRM_0057EDA0_M.cpp
// replaces-volatile: std::list empty(), begin() and end()
