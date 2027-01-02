#include "cSC4TrafficNetworkMap.h"

#pragma code_seg(".text$004AE350")
bool cSC4TrafficNetworkMap::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid)
	{
	case 0xca0f81b9: *ppvObj = static_cast<cISC4TrafficNetworkMap *>(this); AddRef(); return true;
	case 1: *ppvObj = static_cast<cIGZMessageTarget *>(this); AddRef(); return true;
	case 0x452294aa: *ppvObj = static_cast<cIGZMessageTarget2 *>(this); AddRef(); return true;
	case 0xe4fda3d4: *ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
