#include "cSC4NeighborConnection.h"

#pragma code_seg(".text$006CE000")
bool cSC4NeighborConnection::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 0xe4fda3d4:
		*ppvObj = static_cast<cIGZSerializable *>(this); AddRef(); return true;
	case 1: case 0x773fef2:
		*ppvObj = static_cast<cISC4NeighborConnection *>(this); AddRef(); return true;
	}
	return false;
}
#pragma code_seg()
