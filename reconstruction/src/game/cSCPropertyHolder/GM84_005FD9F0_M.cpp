#include "cIGZUnknownList.h"
#include "cSCPropertyHolder.h"
#include "cRZUnknownList.h"

#pragma code_seg(".text$005FD9F0")
bool cSCPropertyHolder::GetPropertyList(cIGZUnknownList **list) const
{
	if (list)
	{
		cIGZUnknownList *result = new cRZUnknownList();
		result->AddRef();
		for (tProperties::const_iterator it = properties.begin(); it != properties.end(); it++)
			result->Push_Front(it->property);
		*list = result;
		return true;
	}
	return false;
}
#pragma code_seg()
