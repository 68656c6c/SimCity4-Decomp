// flags: o1
// cRZCmdLine::ConvertStringArrayToString: joins the arguments with blanks and puts those that contain white space in quotes.
#include <vector>
#include <string.h>
#include <string>
#include "cRZString.h"
#include "cIGZCmdLine.h"
#include "cRZCmdLine.h"

// codegen-only: __forceinline. The same helper as in the integrated ConvertStringToStringArray (0x00914C70), where it is needed
// too: with plain inline /O1 calls it, and 179 rows differ there and 85 here.
__forceinline bool IsSpace_00914174(char c) { return c == '\n' || c == '\t' || c == ' '; }
#pragma code_seg(".text$00914174")
void cRZCmdLine::ConvertStringArrayToString(const std::vector<cRZString> &array, cRZString &str)
{
	str.erase();
	for (uint32_t i = 0, count = array.size(); i < count; i++)
	{
		bool quoted = false;
		for (uint32_t j = 0, length = array[i].length(); j < length; j++)
		{
			if (IsSpace_00914174(array[i][j]))
			{
				quoted = true;
				break;
			}
		}
		if (quoted)
		{
			str.push_back('"');
		}
		str.append(array[i]);
		if (quoted)
		{
			str.push_back('"');
		}
		if (i + 1 < count)
		{
			str.push_back(' ');
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
