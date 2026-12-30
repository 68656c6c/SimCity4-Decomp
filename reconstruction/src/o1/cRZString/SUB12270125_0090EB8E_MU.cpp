// flags: o1
// cRZString extras (BeginsWith ... SplitTokenSeparated_0090EB8E, MakeLower/Upper).
// Names of LTrim_0090EB8E/RTrim_0090EB8E/Mid/Left/Strcat_0090EB8E/SplitTokenDelimited_0090EB8E are inferred (Scion).
#include <string.h>
#include <string>
#include <vector>
#include <algorithm>
#include "cRZString.h"

extern "C" int __cdecl islower(int);
extern "C" int __cdecl toupper(int);

// codegen-only: noinline with a visible body. The original calls the out-of-line copy (0x0049D0C0); without
// noinline cl expands it here (0.006), as a plain declaration esi and edi change places (0.215).
// (body not byte-verified here)
template <> inline __declspec(noinline) void std::vector<wchar_t>::resize(size_type count)
{
	resize(count, wchar_t());
}

void RZStringToWide_0090EB8E(const cIGZString &src, wchar_t *dest, uint32_t *length, uint32_t encoding);  // 0x009113EF
void RZWideToRZString_0090EB8E(const wchar_t *src, uint32_t length, uint32_t encoding, cRZString *dest);  // 0x00911358

#pragma code_seg(".text$0090EB8E")
void cRZString::MakeUpper()
{
	iterator last = end();
	for (iterator it = begin(); it != last; ++it)
	{
		char c = *it;
		if ((unsigned char)c < 0x7F)
		{
			if (islower(c))
				c = toupper(c);
			*it = c;
		}
		else
		{
			uint32_t length = size();
			std::vector<wchar_t> longText;
			wchar_t shortText[0x100];
			wchar_t *text = shortText;
			if (length > 0x100)
			{
				longText.resize(length);
				text = &longText[0];
			}
			RZStringToWide_0090EB8E(*this, text, &length, 0x10);
			for (uint32_t i = 0; i < length; i++)
				text[i] = towupper(text[i]);
			RZWideToRZString_0090EB8E(text, length, 0x10, this);
			return;
		}
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
