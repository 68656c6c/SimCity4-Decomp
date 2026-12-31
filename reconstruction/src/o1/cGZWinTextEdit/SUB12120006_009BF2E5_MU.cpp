// flags: o1
#include "cGZWinTextEdit.h"

// the resize functions of the original's STLport are called, not inlined
class cLineStartVector : public std::vector<uint32_t>
{
public:
	void resize(uint32_t count, const uint32_t &value);   // 0x006BDF10
};

#pragma code_seg()
#pragma code_seg(".text$009BF2E5")
void cGZWinTextEdit::SetLineLength(uint32_t length, uint32_t line)
{
	if (line > lineStarts.size())
		static_cast<cLineStartVector &>(lineStarts).resize(line, lineStarts[line - 2] + length);
	else if (line > 1)
		lineStarts[line - 1] = lineStarts[line - 2] + length;
	else
		lineStarts[0] = 0;
}
#pragma code_seg()
// submitted: noratheexplora; model claude
