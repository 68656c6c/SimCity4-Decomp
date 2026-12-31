// 00459F30
// near misses for cSC4City (see w26_city1.cpp for the class)
#include <algorithm>
#include <string>
#include <list>
#include <string.h>
#include <vector>
#include "gzcom.h"
#include "cRZUnknown.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#include "cIGZIStream.h"
#include "cIGZMessageTarget2.h"
#include "cIGZOStream.h"
#include "cIGZSerializable.h"
#include "cGZPersistResource.h"
#include "cISC4City.h"
#include "cSC4City.h"

class cIGZMessage2;

#define AT(T, off) (*(T *)((char *)this + (off)))

inline int CellFloor_00459E40(float v)
{
	float t = (v - 0.5f) + 12582912.0f;
	int i = (int)(*(uint32_t *)&t) + (int)0xB4C00000;
	int j = i + 1;
	if (v == (float)j)
		i = j;
	return i;
}

class cISegWrite : public cIGZUnknown { public: virtual void S3(); virtual void S4(); virtual void S5_00459E40(); virtual void S6_00459E40(); virtual void S7_00459E40(); virtual void S8(); virtual void S9_00459E40(); virtual void S10_00459E40(); virtual void S11_00459E40(); virtual void S12(); virtual void S13_00459E40(); virtual void S14_00459E40(); virtual void S15_00459E40(); virtual void S16(); virtual void S17_00459E40(); virtual void S18(); virtual void S19(); virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23(); virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27(); virtual void S28();  virtual void Slot29(const void *key, const void *data, uint32_t size); };

#pragma code_seg(".text$00459E40")
bool cSC4City::WriteRetainedRecords(cISegWrite *seg)
{
	std::list<RetainedRecordData>::iterator end = mRecords.end();
	for (std::list<RetainedRecordData>::iterator it = mRecords.begin(); it != end; ++it)
	{
		RetainedRecordData &r = *it;
		seg->Slot29(&r, r.data.begin(), r.data.size());
	}
	return false;
}
#pragma code_seg()











