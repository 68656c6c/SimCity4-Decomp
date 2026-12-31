// cSC4Advice (clsid 0x8A09F5F4, interface cISC4Advice 0x8A09F5F5; Mac: cSC4Advice in
// ext/mac/.../function-details.tsv, method order of the cISC4Advice interface matches
// the vtable at 0x00A808B8). Layout (inferred): +0 cISC4Advice, +4 cRZUnknown (vtable
// 0xA8089C), +0xC cIGZSerializable (vtable 0xA80884), members from +0x10.
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cIGZString.h"
#include "cIGZIStream.h"
#include "cIGZOStream.h"
#include "cSC4AdviceSubject.h"
#include "cISC4City.h"

extern const float gFloatMin;       // 0x00A81054

extern cISC4City *gSimMgr2;   // 0x00B43CEC

#pragma code_seg(".text$0040CEF0")
cIGZOStream &WriteFloatToStream(cIGZOStream &stream, float value)
{
	stream.SetFloat32(value);
	return stream;
}

#pragma code_seg(".text$0040D050")
void cSC4AdviceSubject::ClampLocation()
{
	if (mHasLocation)
	{
		cISC4City *mgr = gSimMgr2;
		float maxX = (float)mgr->CellCountX();
		float maxZ = (float)mgr->CellCountZ();
		if (mX < gFloatMin)
			mX = 0;
		if (mZ < gFloatMin)
			mZ = 0;
		if (mX > maxX)
			mX = maxX;
		if (mZ > maxZ)
			mZ = maxZ;
	}
}

#pragma code_seg()
