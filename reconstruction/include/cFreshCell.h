#ifndef SC4_CFRESHCELL_H
#define SC4_CFRESHCELL_H
// cFreshCell, from src/o1/cFreshCell/SndCellData.cpp
// The class name is the original one (Mac build; vtable 0x00AD4908). The names of the members are ours unless a remark says otherwise; the class ID is 0x7DD9C9F2.

#include <list>
#include "gzcom.h"
#include "cBDDA72DDPos.h"
#include "cIGZString.h"
#include "cRZString.h"

class cI1DD9C9DE : public cIGZUnknown
{
public:
	virtual uint32_t GetValue08() = 0;
	virtual cRZString &GetFilename() = 0;
	virtual bool GetFlag20() = 0;
	virtual uint32_t GetValue24() = 0;
	virtual uint32_t GetValue28() = 0;
	virtual uint32_t GetValue2C() = 0;
	virtual bool GetVolIsRandom() = 0;
	virtual bool GetPanIsRandom() = 0;
	virtual uint32_t GetValue34() = 0;
	virtual uint32_t GetValue38() = 0;
	virtual uint32_t GetValue3C() = 0;
	virtual int32_t GetChance() = 0;
	virtual bool GetFlag44() = 0;
	virtual uint32_t GetValue48() = 0;
	virtual uint32_t GetValue4C() = 0;
	virtual bool GetFlag50() = 0;
	virtual uint32_t GetValue54() = 0;
	virtual uint32_t GetValue58() = 0;
	virtual int32_t GetType() = 0;
	virtual bool GetFlag60() = 0;
	virtual bool SetValue08(uint32_t value) = 0;
	virtual bool SetName(const cIGZString &name) = 0;
	virtual bool SetFlag20(bool value) = 0;
	virtual bool SetValue24(uint32_t value) = 0;
	virtual bool SetValue28(uint32_t value) = 0;
	virtual bool SetPanZ(uint32_t value) = 0;
	virtual bool SetFlag30(bool value) = 0;
	virtual bool SetFlag31(bool value) = 0;
	virtual bool SetFadeInTime(uint32_t value) = 0;
	virtual bool SetValue38(uint32_t value) = 0;
	virtual bool SetStartDelay(uint32_t value) = 0;
	virtual bool SetChance(int32_t value) = 0;
	virtual bool SetFlag44(bool value) = 0;
	virtual bool SetValue48(uint32_t value) = 0;
	virtual bool SetValue4C(uint32_t value) = 0;
	virtual bool SetFlag50(bool value) = 0;
	virtual bool SetRandPitchShiftLow(uint32_t value) = 0;
	virtual bool SetRandPitchShiftHigh(uint32_t value) = 0;
	virtual bool SetGroupId(int32_t value) = 0;
	virtual bool SetStereoSample(bool value) = 0;
};

// (its destructor is implicit and not virtual)
class cFreshCell : public cI1DD9C9DE
{
public:
	cFreshCell();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetValue08();
	virtual cRZString &GetFilename();
	virtual bool GetFlag20();
	virtual uint32_t GetValue24();
	virtual uint32_t GetValue28();
	virtual uint32_t GetValue2C();
	virtual bool GetVolIsRandom();
	virtual bool GetPanIsRandom();
	virtual uint32_t GetValue34();
	virtual uint32_t GetValue38();
	virtual uint32_t GetValue3C();
	virtual int32_t GetChance();
	virtual bool GetFlag44();
	virtual uint32_t GetValue48();
	virtual uint32_t GetValue4C();
	virtual bool GetFlag50();
	virtual uint32_t GetValue54();
	virtual uint32_t GetValue58();
	virtual int32_t GetType();
	virtual bool GetFlag60();
	virtual bool SetValue08(uint32_t value);
	virtual bool SetName(const cIGZString &name);
	virtual bool SetFlag20(bool value);
	virtual bool SetValue24(uint32_t value);
	virtual bool SetValue28(uint32_t value);
	virtual bool SetPanZ(uint32_t value);
	virtual bool SetFlag30(bool value);
	virtual bool SetFlag31(bool value);
	virtual bool SetFadeInTime(uint32_t value);
	virtual bool SetValue38(uint32_t value);
	virtual bool SetStartDelay(uint32_t value);
	virtual bool SetChance(int32_t value);
	virtual bool SetFlag44(bool value);
	virtual bool SetValue48(uint32_t value);
	virtual bool SetValue4C(uint32_t value);
	virtual bool SetFlag50(bool value);
	virtual bool SetRandPitchShiftLow(uint32_t value);
	virtual bool SetRandPitchShiftHigh(uint32_t value);
	virtual bool SetGroupId(int32_t value);
	virtual bool SetStereoSample(bool value);

protected:
	uint32_t refCount;                    // +0x04
	uint32_t value08;                     // +0x08
	cRZString name;                       // +0x0C
	bool flag20;                          // +0x20
	uint32_t value24;                     // +0x24
	uint32_t value28;                     // +0x28
	uint32_t value2C;                     // +0x2C
	bool flag30;                          // +0x30
	bool flag31;                          // +0x31
	uint32_t value34;                     // +0x34
	uint32_t value38;                     // +0x38
	uint32_t value3C;                     // +0x3C
	int32_t chance;                       // +0x40
	bool flag44;                          // +0x44
	uint32_t value48;                     // +0x48
	uint32_t value4C;                     // +0x4C
	bool flag50;                          // +0x50
	uint32_t value54;                     // +0x54
	uint32_t value58;                     // +0x58
	int32_t type;                         // +0x5C
	bool flag60;                          // +0x60
	std::list<cBDDA72DDPos> linked;       // +0x64
};

#endif
