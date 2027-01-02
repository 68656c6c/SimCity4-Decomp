#include "cSC4BusinessUnit.h"
#include "cIGZOStream.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$006C0370")
bool cSC4BusinessUnit::Write(cIGZOStream &stream)
{
	stream.SetUint16(1);
	stream.SetUint32(mMembers.size());
	for (std::list<cRZAutoRefCount<cISC4Lot> >::iterator it = mMembers.begin(); it != mMembers.end(); ++it)
		SC4WriteGZSerializable(stream, *it);
	return stream.GetError() ? false : true;
}
#pragma code_seg()
