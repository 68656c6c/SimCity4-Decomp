#include "cSC4OrdinanceSimulator.h"

#pragma code_seg(".text$0080D340")
bool cSC4OrdinanceSimulator::QueryInterface(uint32_t riid, void **ppvObj)
{
	switch (riid) {
	case 1:
	case 0x41193c3a:
		*ppvObj = this;
		AddRef();
		return true;
	case 0x452294aa:
		*ppvObj = (cIGZMessageTarget2*)this;
		AddRef();
		return true;
	case 0xe4fda3d4:
		*ppvObj = (cIGZSerializable*)this;
		AddRef();
		return true;
	}
	return false;
}
#pragma code_seg()
