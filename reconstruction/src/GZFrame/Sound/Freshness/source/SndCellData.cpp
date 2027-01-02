// flags: o1
// cFreshCell (name from the Mac build; class ID 0x7DD9C9F2, interface 0x1DD9C9DE,
// vtable 0x00AD4908, 0x68 bytes): one cell's data in the 64x64 grid of the
// cFreshScore data record (see w3_3c1cf59e.cpp): a name, a chance index
// (+0x40), a type (+0x5C) and a list of linked cells (+0x64), with a getter
// and a setter for each field. Most getters and some setters are shared with
// other classes (identical code folding) and are defined there. Names are
// inferred, except the ten methods that the 64-bit Mac edition names.
#include <list>
#include "cRZString.h"
#include "cBDDA72DDPos.h"
#include "cFreshCell.h"

#pragma code_seg(".text$00945DCC")
cFreshCell::cFreshCell()
	: refCount(0), value08(0), flag20(false), value24(0x400), value28(0x200), value2C(0x200),
	  flag30(false), flag31(false), value34(0), value38(0), value3C(0), flag44(false),
	  value48(8), value4C(0), flag50(true), value54(0), value58(0), type(0), flag60(false)
{
}

#pragma code_seg(".text$00945FFC")
uint32_t cFreshCell::Release()
{
	if (refCount <= 1)
	{
		delete this;
		return 0;
	}
	return --refCount;
}

#pragma code_seg(".text$00945E3B")
cRZString &cFreshCell::GetFilename()
{
	return name;
}

#pragma code_seg(".text$00945E53")
bool cFreshCell::SetName(const cIGZString &newName)
{
	static_cast<cIGZString &>(name) = newName;
	return true;
}

#pragma code_seg(".text$00945E47")
bool cFreshCell::SetValue08(uint32_t value)
{
	value08 = value;
	return true;
}

#pragma code_seg(".text$00945E64")
bool cFreshCell::SetFlag20(bool value)
{
	flag20 = value;
	return true;
}

#pragma code_seg(".text$00945E70")
bool cFreshCell::SetValue24(uint32_t value)
{
	value24 = value;
	return true;
}

#pragma code_seg(".text$00945E7C")
bool cFreshCell::SetPanZ(uint32_t value)
{
	value2C = value;
	return true;
}

#pragma code_seg(".text$00945E3F")
bool cFreshCell::GetVolIsRandom()
{
	return flag30;
}

#pragma code_seg(".text$00945E88")
bool cFreshCell::SetFlag30(bool value)
{
	flag30 = value;
	return true;
}

#pragma code_seg(".text$00945E43")
bool cFreshCell::GetPanIsRandom()
{
	return flag31;
}

#pragma code_seg(".text$00945E94")
bool cFreshCell::SetFlag31(bool value)
{
	flag31 = value;
	return true;
}

#pragma code_seg(".text$00945EA0")
bool cFreshCell::SetFadeInTime(uint32_t value)
{
	value34 = value;
	return true;
}

#pragma code_seg(".text$00945EAC")
bool cFreshCell::SetValue38(uint32_t value)
{
	value38 = value;
	return true;
}

#pragma code_seg(".text$00945EB8")
bool cFreshCell::SetStartDelay(uint32_t value)
{
	value3C = value;
	return true;
}

#pragma code_seg(".text$00945EC4")
bool cFreshCell::SetFlag44(bool value)
{
	flag44 = value;
	return true;
}

#pragma code_seg(".text$00945ED0")
bool cFreshCell::SetValue48(uint32_t value)
{
	value48 = value;
	return true;
}

#pragma code_seg(".text$00945EDC")
bool cFreshCell::SetValue4C(uint32_t value)
{
	value4C = value;
	return true;
}

#pragma code_seg(".text$00945EE8")
bool cFreshCell::SetFlag50(bool value)
{
	flag50 = value;
	return true;
}

#pragma code_seg(".text$00945EF4")
bool cFreshCell::SetRandPitchShiftLow(uint32_t value)
{
	value54 = value;
	return true;
}

#pragma code_seg(".text$00945F00")
bool cFreshCell::SetRandPitchShiftHigh(uint32_t value)
{
	value58 = value;
	return true;
}

#pragma code_seg(".text$00945F0C")
bool cFreshCell::SetGroupId(int32_t value)
{
	type = value;
	return true;
}

#pragma code_seg(".text$00945F18")
bool cFreshCell::SetStereoSample(bool value)
{
	flag60 = value;
	return true;
}

#pragma code_seg(".text$0094578A")
bool cFreshCell::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 1)
		*outPtr = this;
	else if (iid == 0x1DD9C9DE)
		*outPtr = this;
	else
		return false;
	AddRef();
	return true;
}
