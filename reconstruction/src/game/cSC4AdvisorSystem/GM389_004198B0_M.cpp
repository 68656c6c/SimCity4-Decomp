#include "cIGZIStream.h"
#include "cSC4AdvisorSystem.h"
#include "SC4LoadSave.h"

// This function tests for an assignment to itself, which the shared smart pointer leaves out.
template <> inline cRZAutoRefCount<cISC4Advisor> &cRZAutoRefCount<cISC4Advisor>::operator=(const cRZAutoRefCount<cISC4Advisor> &other)
{
	if (&other != this)
		*this = other.p;
	return *this;
}

#pragma code_seg(".text$004198B0")
bool cSC4AdvisorSystem::Read(cIGZIStream &in)
{
	uint16_t version;
	in.GetUint16(version);
	if (version != 1)
		return false;
	int32_t count;
	in.GetSint32(count);
	while (count--) {
		cRZAutoRefCount<cISC4Advisor> advisor;
		SC4ReadGZSerializable(in, 0xCA09F544, reinterpret_cast<void **>(&advisor), false);
		int32_t advisorID;
		in.GetSint32(advisorID);
		mAdvisors[advisorID] = advisor;
	}
	return mLoadedFromSave = !in.GetError();
}
#pragma code_seg()
