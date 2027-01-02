#include "cSC4TractDeveloper.h"

#pragma code_seg(".text$0070CAA0")
cIGZUnknown *CreateTractDeveloper()   // our name
{
	return static_cast<cISC4TractDeveloper *>(new cSC4TractDeveloper);
}
#pragma code_seg()
