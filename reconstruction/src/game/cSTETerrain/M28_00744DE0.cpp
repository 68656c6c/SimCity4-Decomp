typedef unsigned int uint32_t;
void RZSTLFree(void *);

class cISCPropertyHolder;

// The id of an effect (cSTETerrain::GetEffectIDProperty, 0x00747CE0, reads it).
struct sBrushEffect { uint32_t group, instance; };

// A terrain brush, as far as 00747DE0 fills it; 0x70 bytes, see 0074FC70. The name is the original one: the Mac symbol is
// cSTETerrain::ReadBrushUIProperties(cISCPropertyHolder*, cSTETerrain::tBrushDescription&). Names of the members inferred.
struct tBrushDescription
{
	char pad_0x00[0x38];
	sBrushEffect effects[4];       // 0x38
	uint32_t value58;       // 0x58
	uint32_t value5c;       // 0x5c
};

bool FUN_00747ce0(cISCPropertyHolder *properties, uint32_t id, sBrushEffect *effect);
bool FUN_005fd480(cISCPropertyHolder *properties, uint32_t id, uint32_t *value);

// The memory of a vector of floats (as in 0074FC70).
struct sBuffer
{
	void *begin, *end, *capacity;
	~sBuffer() { if (begin) RZSTLFree(begin); }
};

// One component of a brush, 0x4c bytes: an element of the vector at +0x18 of tBrushDescription. Name inferred; all members: 0074FC70.
struct sBrushComponent
{
	char pad_0x00[0x10];
	sBuffer buffer10;
	sBuffer buffer1c;
	char pad_0x28[0x18];
	sBuffer buffer40;
	~sBrushComponent();
};

// The part of the water simulation grid that 00744DE0 and 00747720 use (names inferred, offsets from the binary).
struct sWaterCell { float level; char pad_0x04[0x20]; };
struct sWaterCells { char pad_0x00[0x18]; sWaterCell *cells; };
struct sWaterRect { int left, top, right, bottom; };

class cWaterGrid
{
public:
	void CopyLevels(const sWaterRect *area);   // 0x00744DE0
	void Step();                               // 0x007467F0
	void StartFlood();                       // 0x00747720

private:
	char pad_0x00[0x24];
	sWaterCells *mCells;          // +0x24
	char pad_0x28[0x38 - 0x28];
	int mWidth;                   // +0x38
	char pad_0x3c[0x40 - 0x3c];
	sWaterRect mArea;             // +0x40
	char pad_0x50[0xd4 - 0x50];
	bool mActive;                 // +0xd4
	char pad_0xd5[0xe0 - 0xd5];
	float *mLevels;               // +0xe0
	char pad_0xe4[0x19c - 0xe4];
	sWaterRect mSource;           // +0x19c
	int mStep;                    // +0x1ac
};

#pragma code_seg(".text$00744DE0")
void cWaterGrid::CopyLevels(const sWaterRect *area)
{
	for (int y = area->top; y <= area->bottom; y++)
	{
		int x = area->left;
		int index = mWidth * y + x;
		for (; x <= area->right; x++, index++)
			mLevels[index] = mCells->cells[index].level;
	}
}

#pragma code_seg(".text$00747720")
void cWaterGrid::StartFlood()
{
	CopyLevels(&mArea);
	mStep = 0;
	mSource.top = 20;
	mSource.left = 20;
	mSource.right = 40;
	mSource.bottom = 40;
	for (int y = 20; y < mSource.bottom; y++)
	{
		int index = mWidth * y + mSource.left;
		for (int x = mSource.left; x < mSource.right; x++, index++)
			mCells->cells[index].level += 500.0f;
	}
	mActive = true;
	Step();
}

#pragma code_seg(".text$00747DA0")
sBrushComponent::~sBrushComponent()
{
}

#pragma code_seg(".text$00747DE0")
bool ReadBrushUIProperties_00747DE0(cISCPropertyHolder *properties, tBrushDescription *brush)
{
	if (!FUN_00747ce0(properties, 0xaa2ed800, &brush->effects[0]))
	{
		brush->effects[0].group = 0xea3169e6;
		brush->effects[0].instance = 2;
	}
	if (!FUN_00747ce0(properties, 0xaa2ed801, &brush->effects[1]))
	{
		brush->effects[1].group = 0xea3169e6;
		brush->effects[1].instance = 1;
	}
	if (!FUN_00747ce0(properties, 0xaa2ed802, &brush->effects[2]))
	{
		brush->effects[2].group = 0xea3169e6;
		brush->effects[2].instance = 4;
	}
	if (!FUN_00747ce0(properties, 0xaa2ed803, &brush->effects[3]))
	{
		brush->effects[3].group = 0xea3169e6;
		brush->effects[3].instance = 3;
	}
	if (!FUN_005fd480(properties, 0xaa2ed804, &brush->value58))
		brush->value58 = 0x71e5700;
	if (!FUN_005fd480(properties, 0xaa2ed805, &brush->value5c))
		brush->value5c = 0x71e5705;
	return true;
}

#pragma code_seg(".text$00749F50")
void FUN_00749f50(sBrushComponent *first, sBrushComponent *last)
{
	for (; first != last; ++first)
		first->~sBrushComponent();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/cSTETerrain/M28_00744DE0.cpp
// merge-vas: 00747720
