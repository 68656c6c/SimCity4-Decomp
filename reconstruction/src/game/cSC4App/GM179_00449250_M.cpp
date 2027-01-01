#include "cSC4App.h"

#pragma code_seg(".text$00449250")
bool cSC4App::QueryInterface(uint32_t iid, void **outPtr)
{
	if (iid == 0xe98b2f57)
	{
		*outPtr = static_cast<cIGZMessageTarget *>(this);
		AddRef();
		return true;
	}
	if (iid == 0x452294aa)
	{
		*outPtr = static_cast<cIGZMessageTarget2 *>(this);
		AddRef();
		return true;
	}
	if (iid == 0xc6ae7085)
	{
		*outPtr = static_cast<cIGZWinMessageTarget *>(this);
		AddRef();
		return true;
	}
	if (iid == 0x26ce01c0)
	{
		*outPtr = static_cast<cISC4App *>(this);
		AddRef();
		return true;
	}
	if (iid == 0xca263481)
	{
		*outPtr = this;
		AddRef();
		return true;
	}
	return cGZApp::QueryInterface(iid, outPtr);
}
#pragma code_seg()
