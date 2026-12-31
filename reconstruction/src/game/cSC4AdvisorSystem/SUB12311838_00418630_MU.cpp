// cSC4AdvisorSystem::GetGZCLSID, vtable 00A82A88 slot 5 (+0x14); the class id is the one of the Mac build.
#include "gzcom.h"

class cSC4AdvisorSystem
{
public:
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual uint32_t GetGZCLSID() const;
};

#pragma code_seg(".text$00418630")
uint32_t cSC4AdvisorSystem::GetGZCLSID() const
{
	return 0x4A0DD616;
}
#pragma code_seg()
