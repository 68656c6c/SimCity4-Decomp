#include <vector>

class cEntry_00678FF0
{
public:
	~cEntry_00678FF0();
};

class cReader_00678FF0
{
public:
	void Reset();
};

class cOwner_00678FF0
{
public:
	void Clear();

private:
	char pad_0x00[0x6c];
	cReader_00678FF0 reader;                    // +0x6c
	char pad_0x6d[0x13];
	std::vector<cEntry_00678FF0 *> entries;     // +0x80
};

#pragma code_seg(".text$00678FF0")
void cOwner_00678FF0::Clear()
{
	reader.Reset();
	for (unsigned int i = 0; i < entries.size(); ++i)
		delete entries[i];
	entries.clear();
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/nSCRes/PRM_00678FF0_M.cpp
// replaces-volatile: std::vector size(), operator[] and clear()
