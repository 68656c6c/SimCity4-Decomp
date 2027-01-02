// flags: o1
#include "cGZWinTextEdit.h"

uint16_t GetUTF16Character(const char *text, uint32_t *length, int encoding);      // 0x009115F0
uint16_t GetPreviousUTF16Character(const char *text, uint32_t *length, int encoding);   // 0x0091163F
int UTF16GetThaiCharLevel(uint32_t c1, uint32_t c2, uint32_t c3);   // 0x00911A40

#pragma code_seg()
#pragma code_seg(".text$009BE614")
uint32_t cGZWinTextEdit::FixBadCharacterComposition(cRZString &text, const cRZString &before, uint32_t index)
{
	uint32_t removed = 0;
	uint32_t i = 0;
	uint32_t prevLen = index;
	uint16_t prev = GetPreviousUTF16Character(before.begin() + index, &prevLen, characterSet);
	while (i < text.size())
	{
		uint32_t len = text.size() - i;
		uint16_t c = GetUTF16Character(text.begin() + i, &len, characterSet);
		if (len > 0)
		{
			int breakType = UTF16GetThaiCharLevel(c, prev, 0);
			if (!breakType)
			{
				removed += len;
				text.erase(i, len);
			}
			else
			{
				i += len;
				prev = c;
			}
		}
		else
		{
			len = text.size() - i;
			removed += len;
			text.erase(i, len);
		}
	}
	return removed;
}
#pragma code_seg()
