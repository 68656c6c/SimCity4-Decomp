#include "cRZURL.h"

#pragma code_seg(".text$008216C0")
const cRZString &cRZURL::GetFullURL() const
{
	return mURL;
}

#pragma code_seg(".text$008216D0")
int cRZURL::GetPort() const
{
	return mPort;
}
#pragma code_seg()
