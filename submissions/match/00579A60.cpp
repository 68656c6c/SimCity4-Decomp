#include <list>

struct sRect_00579A60
{
	int left, top, right, bottom;

	bool Intersects(const sRect_00579A60 &other) const
	{
		return right >= other.left && left <= other.right && bottom >= other.top && top <= other.bottom;
	}
};

class cIOccupant_00579A60
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void GetCellRect(sRect_00579A60 &rect);   // +0x2c
};

struct sFire_00579A60
{
	int field_0x00;
	cIOccupant_00579A60 occupant;   // +0x04
};

class cSC4DisasterInstanceFire_00579A60
{
public:
	int GetFireCountInCellRect(const sRect_00579A60 &area);

private:
	char pad_0x00[0xd8];
	std::list<sFire_00579A60 *> fires;   // +0xd8
};

#pragma code_seg(".text$00579A60")
int cSC4DisasterInstanceFire_00579A60::GetFireCountInCellRect(const sRect_00579A60 &area)
{
	int count = 0;
	if (fires.empty())
		return 0;
	std::list<sFire_00579A60 *>::iterator it = fires.begin();
	std::list<sFire_00579A60 *>::iterator end = fires.end();
	while (it != end)
	{
		sRect_00579A60 rect;
		(*it++)->occupant.GetCellRect(rect);
		if (area.Intersects(rect))
			++count;
	}
	return count;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4DisasterInstanceFire/PRM_00579A60_M.cpp
// replaces-volatile: std::list iterators
