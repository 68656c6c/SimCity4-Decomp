// Starts a leak at a pipe, unless its cell has one already.
#include <list>
#include "cISC4Occupant.h"
#include "cS3DVector3.h"

class cISC4VisualEffect;

extern float gInitialCoordinate_0057C7C0;   // 0x00B22B5C

class cSC4UndergroundOccupant_0057C7C0 : public cIGZUnknown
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
	virtual void vfn_0x60_0057C7C0() = 0;
	virtual void vfn_0x64_0057C7C0() = 0;
	virtual void vfn_0x68_0057C7C0() = 0;
	virtual void vfn_0x6c_0057C7C0() = 0;
	virtual void vfn_0x70_0057C7C0() = 0;
	virtual void vfn_0x74_0057C7C0() = 0;
	virtual void vfn_0x78_0057C7C0() = 0;
	virtual void vfn_0x7c_0057C7C0() = 0;
	virtual void vfn_0x80_0057C7C0() = 0;
	virtual void vfn_0x84_0057C7C0() = 0;
	virtual void vfn_0x88_0057C7C0() = 0;
	virtual void vfn_0x8c_0057C7C0() = 0;
	virtual void vfn_0x90_0057C7C0() = 0;
	virtual void vfn_0x94_0057C7C0() = 0;
	virtual void vfn_0x98_0057C7C0() = 0;
	virtual void vfn_0x9c_0057C7C0() = 0;
	virtual void vfn_0xa0_0057C7C0() = 0;
	virtual void vfn_0xa4_0057C7C0() = 0;
	virtual void vfn_0xa8_0057C7C0() = 0;
	virtual void vfn_0xac_0057C7C0() = 0;
	virtual void vfn_0xb0_0057C7C0() = 0;
	virtual void vfn_0xb4_0057C7C0() = 0;
	virtual void vfn_0xb8_0057C7C0() = 0;
	virtual void vfn_0xbc_0057C7C0() = 0;
	virtual void vfn_0xc0_0057C7C0() = 0;
	virtual void vfn_0xc4_0057C7C0() = 0;
	virtual void vfn_0xc8_0057C7C0() = 0;
	virtual void vfn_0xcc_0057C7C0() = 0;
	virtual void vfn_0xd0_0057C7C0() = 0;
	virtual void vfn_0xd4_0057C7C0() = 0;
	virtual void vfn_0xd8_0057C7C0() = 0;
	virtual void vfn_0xdc_0057C7C0() = 0;
	virtual void vfn_0xe0_0057C7C0() = 0;
	virtual void vfn_0xe4_0057C7C0() = 0;
	virtual void vfn_0xe8_0057C7C0() = 0;
	virtual void GetOccupiedCell(uint32_t &x, uint32_t &z) = 0;   // +0xec
};

class cSC4PipeOccupant_0057C7C0 : public cSC4UndergroundOccupant_0057C7C0, public cISC4Occupant
{
};

class cSC4DisasterInstancePipeBurst_0057C7C0
{
public:
	struct tLeakyPipe_0057C7C0
	{
		tLeakyPipe_0057C7C0() : position(gInitialCoordinate_0057C7C0, gInitialCoordinate_0057C7C0, gInitialCoordinate_0057C7C0) {}

		cS3DVector3 position;
		uint32_t x;
		uint32_t z;
		uint32_t elapsedTime;
		uint32_t timeToBurst;
		cISC4VisualEffect *effect;
	};

	bool StartLeakAtPipe(cSC4PipeOccupant_0057C7C0 *pipe);
	void CreateLeakEffectForPipe_0057C7C0(tLeakyPipe_0057C7C0 &leak);

	char unknown_0x00[0x28];
	std::list<tLeakyPipe_0057C7C0> leaks;
};

#pragma code_seg(".text$0057C7C0")
bool cSC4DisasterInstancePipeBurst_0057C7C0::StartLeakAtPipe(cSC4PipeOccupant_0057C7C0 *pipe)
{
	uint32_t x, z;
	pipe->GetOccupiedCell(x, z);

	std::list<tLeakyPipe_0057C7C0>::iterator it = leaks.begin();
	while (it != leaks.end())
	{
		if (it->x == x && it->z == z)
			return false;
		++it;
	}

	leaks.push_back(tLeakyPipe_0057C7C0());
	tLeakyPipe_0057C7C0 &leak = leaks.back();
	pipe->GetPosition(&leak.position);
	leak.x = x;
	leak.z = z;
	leak.effect = NULL;
	CreateLeakEffectForPipe_0057C7C0(leak);
	return true;
}
#pragma code_seg()
