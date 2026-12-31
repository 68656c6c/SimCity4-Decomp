// flags: o1
#include "cGZWinTextEdit.h"
#include <string.h>

uint32_t RZCharLength(const char *text, uint32_t length, int encoding);   // 0x009106A9

#pragma code_seg()
#pragma code_seg(".text$009BF335")
uint32_t cGZWinTextEdit::RemoveBadCharacters(char *text, uint32_t &length)
{
	uint32_t removed = 0;
	if (editFlags & kFlagSingleLine)
	{
		uint32_t n = length;
		cRZString kept;
		for (uint32_t i = 0; i < n; )
		{
			char *p = text + i;
			uint32_t clen = RZCharLength(p, n - i, characterSet);
			if (*p == '\n')
				removed += clen;
			else
				kept.append(p, clen);
			i += clen;
		}
		if (removed)
		{
			strncpy(text, kept.data(), length);
			length = kept.size();
		}
	}
	return removed;
}

#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/o1/cGZWinTextEdit/D49_StripNewlines.cpp
