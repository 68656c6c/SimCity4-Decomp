//@@block 0057C7C0
// Starts a leak at a pipe, unless its cell has one already.
#include <list>
#include "cISC4Occupant.h"
#include "cS3DVector3.h"

class cISC4VisualEffect;

extern float gInitialCoordinate;   // 0x00B22B5C

class cSC4UndergroundOccupant : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0;
	virtual void vfn_0x10() = 0;
	virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0;
	virtual void vfn_0x1c() = 0;
	virtual void vfn_0x20() = 0;
	virtual void vfn_0x24() = 0;
	virtual void vfn_0x28() = 0;
	virtual void vfn_0x2c() = 0;
	virtual void vfn_0x30() = 0;
	virtual void vfn_0x34() = 0;
	virtual void vfn_0x38() = 0;
	virtual void vfn_0x3c() = 0;
	virtual void vfn_0x40() = 0;
	virtual void vfn_0x44() = 0;
	virtual void vfn_0x48() = 0;
	virtual void vfn_0x4c() = 0;
	virtual void vfn_0x50() = 0;
	virtual void vfn_0x54() = 0;
	virtual void vfn_0x58() = 0;
	virtual void vfn_0x5c() = 0;
	virtual void vfn_0x60() = 0;
	virtual void vfn_0x64() = 0;
	virtual void vfn_0x68() = 0;
	virtual void vfn_0x6c() = 0;
	virtual void vfn_0x70() = 0;
	virtual void vfn_0x74() = 0;
	virtual void vfn_0x78() = 0;
	virtual void vfn_0x7c() = 0;
	virtual void vfn_0x80() = 0;
	virtual void vfn_0x84() = 0;
	virtual void vfn_0x88() = 0;
	virtual void vfn_0x8c() = 0;
	virtual void vfn_0x90() = 0;
	virtual void vfn_0x94() = 0;
	virtual void vfn_0x98() = 0;
	virtual void vfn_0x9c() = 0;
	virtual void vfn_0xa0() = 0;
	virtual void vfn_0xa4() = 0;
	virtual void vfn_0xa8() = 0;
	virtual void vfn_0xac() = 0;
	virtual void vfn_0xb0() = 0;
	virtual void vfn_0xb4() = 0;
	virtual void vfn_0xb8() = 0;
	virtual void vfn_0xbc() = 0;
	virtual void vfn_0xc0() = 0;
	virtual void vfn_0xc4() = 0;
	virtual void vfn_0xc8() = 0;
	virtual void vfn_0xcc() = 0;
	virtual void vfn_0xd0() = 0;
	virtual void vfn_0xd4() = 0;
	virtual void vfn_0xd8() = 0;
	virtual void vfn_0xdc() = 0;
	virtual void vfn_0xe0() = 0;
	virtual void vfn_0xe4() = 0;
	virtual void vfn_0xe8() = 0;
	virtual void GetOccupiedCell(uint32_t &x, uint32_t &z) = 0;   // +0xec
};

class cSC4PipeOccupant : public cSC4UndergroundOccupant, public cISC4Occupant
{
};

class cSC4DisasterInstancePipeBurst
{
public:
	struct tLeakyPipe
	{
		tLeakyPipe() : position(gInitialCoordinate, gInitialCoordinate, gInitialCoordinate) {}

		cS3DVector3 position;
		uint32_t x;
		uint32_t z;
		uint32_t elapsedTime;
		uint32_t timeToBurst;
		cISC4VisualEffect *effect;
	};

	bool StartLeakAtPipe(cSC4PipeOccupant *pipe);
	void CreateLeakEffectForPipe(tLeakyPipe &leak);

	char unknown_0x00[0x28];
	std::list<tLeakyPipe> leaks;
};

#pragma code_seg(".text$0057C7C0")
bool cSC4DisasterInstancePipeBurst::StartLeakAtPipe(cSC4PipeOccupant *pipe)
{
	uint32_t x, z;
	pipe->GetOccupiedCell(x, z);

	std::list<tLeakyPipe>::iterator it = leaks.begin();
	while (it != leaks.end())
	{
		if (it->x == x && it->z == z)
			return false;
		++it;
	}

	leaks.push_back(tLeakyPipe());
	tLeakyPipe &leak = leaks.back();
	pipe->GetPosition(&leak.position);
	leak.x = x;
	leak.z = z;
	leak.effect = NULL;
	CreateLeakEffectForPipe(leak);
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
