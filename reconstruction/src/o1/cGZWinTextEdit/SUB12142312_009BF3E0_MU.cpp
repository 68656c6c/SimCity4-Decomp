// flags: o1
#include "cGZWinTextEdit.h"
#include "cIGZFont.h"

// the copies of the library functions that the original calls here
class cLineStartVector : public std::vector<uint32_t>
{
public:
	uint32_t *erase(uint32_t *first, uint32_t *last);   // 0x0040E490
	void resize(uint32_t count);   // 0x00423DB0
};

#pragma code_seg(".text$009BF3E0")
void cGZWinTextEdit::CalculateAllLineLengths(uint32_t startLine)
{
	if (font)
	{
		if (startLine > lineStarts.size() + 1)
			startLine = 0;
		if (text.empty())
		{
			static_cast<cLineStartVector &>(lineStarts).erase(lineStarts.begin(), lineStarts.end());
			insertion.index = 0;
			insertion.column = 0;
			insertion.line = 0;
			return;
		}
		char *p;
		if (startLine > 0)
			p = text.begin() + lineStarts[startLine];
		else
		{
			if (lineStarts.empty())
				AddFirstLineLength();
			p = text.begin();
		}
		char *end = text.begin() + text.size();
		uint32_t line = startLine + 1;
		while (p < end)
		{
			uint32_t n;
			if (visibleWidth && !(editFlags & kFlagSingleLine))
			{
				if (editFlags & kFlagWrap)
					n = font->CalculateWordsToFitInWidth(p, end - p, visibleWidth, 0, 2);
				else
				{
					char *q = p;
					while (q < end && *q != '\n')
						q++;
					if (q != end && *q == '\n')
						q++;
					n = q - p;
				}
			}
			else
				n = end - p;
			p += n;
			if (p >= end && p[-1] != '\n')
				break;
			line++;
			SetLineLength(n, line);
		}
		if (line != lineStarts.size())
			static_cast<cLineStartVector &>(lineStarts).resize(line);
	}
}

#pragma code_seg()
// submitted: noratheexplora
