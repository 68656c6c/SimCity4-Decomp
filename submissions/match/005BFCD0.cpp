#include <vector>

class cISink_005BFCD0
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void Draw(unsigned int index, int *values, unsigned int count);   // +0x14
};

struct sElement_005BFCD0
{
	char pad_0x00[0x38];
	cISink_005BFCD0 *sink;   // +0x38
	int field_0x3c, field_0x40;
};

struct sRange_005BFCD0
{
	unsigned short first, count;
};

class cOwner_005BFCD0
{
public:
	void DrawAll();

private:
	void DrawRange(cISink_005BFCD0 *sink, unsigned int i)
	{
		sink->Draw(i, &values[ranges[i].first], ranges[i].count);
	}

	char pad_0x00[0x114];
	std::vector<sElement_005BFCD0> elements;   // +0x114
	char pad_0x120[0xc];
	std::vector<sRange_005BFCD0> ranges;       // +0x12c
	std::vector<int> values;            // +0x138
};

#pragma code_seg(".text$005BFCD0")
void cOwner_005BFCD0::DrawAll()
{
	for (std::vector<sElement_005BFCD0>::iterator element = elements.begin(); element != elements.end(); ++element)
	{
		for (unsigned int i = 0; i < ranges.size(); ++i)
		{
			if (ranges[i].count > 0)
				DrawRange(element->sink, i);
		}
	}
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/_unsorted/PRM_005BFCD0_M.cpp
// replaces-volatile: std::vector members and an inline helper
