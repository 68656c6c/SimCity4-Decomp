#include "cIGZOStream.h"
#include "cSC4AdvisorSystem.h"
#include "SC4LoadSave.h"

#pragma code_seg(".text$00418D10")
bool cSC4AdvisorSystem::Write(cIGZOStream &out)
{
	out.SetUint16(1);
	out.SetSint32(mAdvisors.size());
	tAdvisors::iterator end = mAdvisors.end();
	for (tAdvisors::iterator it = mAdvisors.begin(); it != end; ++it) {
		cISC4Advisor *advisor = it->second;
		SC4WriteGZSerializable(out, advisor);
		int32_t advisorID = advisor->GetID();
		out.SetSint32(advisorID);
	}
	return !out.GetError();
}
#pragma code_seg()
