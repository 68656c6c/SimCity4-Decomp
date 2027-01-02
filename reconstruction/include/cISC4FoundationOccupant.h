#ifndef SC4_CISC4FOUNDATIONOCCUPANT_H
#define SC4_CISC4FOUNDATIONOCCUPANT_H
// cISC4FoundationOccupant: 13 slots, class table 0x00AA29A0 of cSC4FoundationOccupant; 0x00AA29D4 is the abstract one. Names and order: gzcom-dll (LGPL 2.1,
// https://github.com/nsgomez/gzcom-dll), work/gx/classtables.
// SetFoundationType(), SetMaxHeight() and SetUsage() return bool in gzcom-dll. The functions of the program leave no result.
#include "gzcom.h"

class cISC4Occupant;

class cISC4FoundationOccupant : public cIGZUnknown
{
public:
	virtual cISC4Occupant *AsOccupant() = 0;   // slot 3
	virtual uint32_t GetFoundationType() = 0;
	virtual void SetFoundationType(uint32_t type) = 0;   // 0x006CE240
	virtual float GetMaxHeight() = 0;
	virtual void SetMaxHeight(float height) = 0;   // 0x006CE230
	virtual bool SetSize(const float *size) = 0;   // x, y, z, 0x005D6400
	virtual int32_t GetUsage() = 0;
	virtual void SetUsage(int32_t usage) = 0;   // slot 10, 0x005D6150, kept as one byte
	virtual int32_t GetOrientation() = 0;
	virtual bool SetOrientation(int32_t orientation) = 0;   // 0 to 3, others are limited to that, 0x005D61A0
};

#endif
