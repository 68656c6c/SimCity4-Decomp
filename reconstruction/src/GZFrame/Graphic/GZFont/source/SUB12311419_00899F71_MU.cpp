// flags: o1
// cGZFont::GetStringWidth (0x00899F71): the sum of the advance widths of the characters of a text.
#include "cIGZFont.h"

uint32_t GetComposedCharLength(const void *text, uint32_t length, int codePage);   // 0x00912588

class cGZFont : public cIGZFont
{
public:
	uint32_t GetStringWidth(const void *text, uint32_t length);
	void GetTextAsUnicode(const void *text, uint32_t length, const uint16_t *&unicode, uint32_t &unicodeLength, int buffer, bool shape);   // 0x00899BCA

	char pad_0x04[0x7c - 4];
	int codePage;   // +0x7c, 16 is UTF-16
};

#pragma code_seg(".text$00899F71")
uint32_t cGZFont::GetStringWidth(const void *text, uint32_t length)
{
	uint32_t width = 0;
	if (length)
	{
		const uint16_t *unicode;
		uint32_t unicodeLength;
		GetTextAsUnicode(text, length, unicode, unicodeLength, 4, false);
		int savedCodePage = codePage;
		codePage = 0x10;
		const uint16_t *end = unicode + unicodeLength;
		const uint16_t *p = unicode;
		while (p < end)
		{
			width += GetAdvanceWidth(p, 1);
			// The two arms of each of the three tests are equal, so the tests have no effect. The bytes need them: cl drops the tests, but
			// leaves the unused lea ecx, [ebx - 2] at 0x00899FD2 and the separate test at the loop entry. Found by trial; what the original
			// had is unknown. The logic was compared with the listing.
			uint32_t left = end - 1 >= unicode ? end - p : end - p;
			const uint16_t *next = p + (end - 1 >= unicode ? GetComposedCharLength(p, left, codePage) : GetComposedCharLength(p, left, codePage));
			p = end - 1 >= unicode ? next : next;
		}
		codePage = savedCodePage;
	}
	return width;
}
#pragma code_seg()
