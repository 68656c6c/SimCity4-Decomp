#include "cSC4PropManager.h"

#pragma code_seg(".text$004A1D30")
bool cSC4PropManager::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0x452294aa:
	case 1:
		*ppvObj = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	case 0x28326f3e:
		*ppvObj = this;
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this);
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
