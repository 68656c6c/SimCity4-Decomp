// flags: o1
// cRZString extras (BeginsWith ... SplitTokenSeparated, MakeLower/Upper).
// Names of LTrim/RTrim/Mid/Left/Strcat/SplitTokenDelimited are inferred (Scion).
#include <string.h>
#include <string>
#include <vector>
#include <algorithm>
#include "cRZString.h"

struct sTokS { virtual void V0(); std::string s; uint32_t rc; sTokS(const cRZString &src, uint32_t pos, uint32_t count); };   // ctor 0x00408BE0; implicit dtor (no vptr store)
#pragma code_seg(".text$0090E98C")
cRZString cRZString::SplitToken(const char *delimiter)
{
	if (delimiter == 0)
		return *this;
	uint32_t delimiterLen = strlen(delimiter);
	if (delimiterLen == 0)
		return *this;
	uint32_t pos = find(delimiter, 0, delimiterLen);
	if (pos == npos)
		return cRZString();
	{
		sTokS token(*this, 0, pos);
		erase(0, pos + delimiterLen);
		return *(cRZString *)&token;
	}
}




#pragma code_seg()
