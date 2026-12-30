#include <list>
#include <math.h>

extern const float kEpsilon_00534360;   // 0x00A98E94

struct sPoint_00534360
{
	float x, y, z;

	bool operator==(const sPoint_00534360 &other) const
	{
		return fabs(x - other.x) < kEpsilon_00534360 && fabs(y - other.y) < kEpsilon_00534360 && fabs(z - other.z) < kEpsilon_00534360;
	}
};

typedef std::list<sPoint_00534360>::iterator tPointIterator_00534360;

#pragma code_seg(".text$00534360")
// std::find over a list of points.
tPointIterator_00534360 FindPoint_00534360(tPointIterator_00534360 first, tPointIterator_00534360 last, const sPoint_00534360 &point)
{
	while (first != last && !(*first == point))
		++first;
	return first;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4Helicopter/PRM_00534360_M.cpp
// replaces-volatile: find over std::list iterators returned by value
