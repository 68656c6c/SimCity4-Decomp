#include "cSC4PowerPoleOccupant.h"

#pragma code_seg(".text$0064A030")
bool cSC4PowerPoleOccupant::QueryInterface(uint32_t riid, void **ppvObj)
{
	if (riid == 0xa8c86142)   // cISC4PowerPoleOccupant
	{
		*ppvObj = static_cast<cISC4PowerPoleOccupant *>(this);
		AddRef();
		return true;
	}
	else
	{
		if (riid == 0x9c05c6a)   // the class itself
		{
			*ppvObj = this;
			AddRef();
			return true;
		}
		if (0x452294aa == riid)   // cIGZMessageTarget2
		{
			*ppvObj = static_cast<cIGZMessageTarget2 *>(this);
			AddRef();
			return true;
		}
		if (riid == 0x26a68448)   // the model answers this one, when there is one
		{
			cIS3DModelInstance *ownModel = model;
			if (ownModel)
				return ownModel->QueryInterface(riid, ppvObj);
		}
		else
		{
			if (riid == 0xa9764c8c)
			{
				*ppvObj = this;
				AddRef();
				return true;
			}
		}
		if (cSC4Occupant::QueryInterface(riid, ppvObj))
			return true;
		return cS3DModelInstanceBasic::QueryInterface(riid, ppvObj);
	}
}
#pragma code_seg()
