#include "cSC4ModelMaker.h"

// interface ID 0xC8FCE101, which cSC4FoundationOccupant answers
class cISC4FoundationOccupant : public cIGZUnknown
{
public:
	virtual void vfn_0x0c() = 0; virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0;
	virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0; virtual void vfn_0x20() = 0;
	virtual int32_t GetKind() = 0;   // +0x24, our name
};

#pragma code_seg(".text$00493C80")
bool cSC4ModelMaker::ApplyStateEffectToModels(cISC4Occupant *occupant, uint32_t occupantType, uint32_t state, uint32_t oldState)
{
	switch (occupantType)
	{
	case 0x8a13918a:
	case 0x278128a0:
	case 0x2a183167:
	case 0xa823821e:
	case 0xc772bf98:
		return ApplyLotStateEffect(occupant, occupantType, state, oldState);
	case 0x68fd0c69:
	{
		cRZAutoRefCount<cISC4FoundationOccupant> foundation;
		occupant->QueryInterface(0xc8fce101, foundation.AsPPVoid());
		if (foundation->GetKind() == 1)
		{
			bool result = ApplyLotStateEffect(occupant, 0x68fd0c69, state, oldState);
			return result;
		}
		break;
	}
	}
	return true;
}
#pragma code_seg()
