// flags: o1
// cGZWinSpinner: the function that makes one for the class ID 0x612CE0C4.
#include "cGZWinSpinner.h"

#pragma code_seg(".text$009C5973")
cIGZUnknown *CreateClass612CE0C4()
{
	return static_cast<cIGZWinSpinner *>(new cGZWinSpinner);
}
#pragma code_seg()
