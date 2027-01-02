#include "cSC4BusinessUnit.h"
#include "cIGZIStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$006C09E0")
bool cSC4BusinessUnit::Read(cIGZIStream &stream)
{
	uint16_t version;
	stream.GetUint16(version);
	if (version != 1)
		return false;
	uint32_t count;
	stream.GetUint32(count);
	for (uint32_t i = 0; i < count; i++)
	{
		cISC4Lot *lot = 0;
		SC4ReadGZSerializable(stream, 0xe818fced, reinterpret_cast<void **>(&lot), false);
		mMembers.push_back(cRZAutoRefCount<cISC4Lot>(lot));
		lot->Release();
	}
	return stream.GetError() ? false : true;
}
#pragma code_seg()
