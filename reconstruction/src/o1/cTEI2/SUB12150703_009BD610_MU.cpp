// flags: o1
#include "cGZWinTextEdit.h"

#pragma code_seg(".text$009BD610")
#pragma optimize("y", off)
bool cGZWinTextEdit::GetIndexFromLineAndColumn(uint32_t line, uint32_t column, uint32_t &index)
{
	if (!lineStarts.empty() && !text.empty())
	{
		uint32_t count = lineStarts.size();
		if (line < count)
			index = lineStarts[line] + column;
		else
			index = lineStarts[count - 1] + column;
		if (index <= text.size())
			return true;
		index = text.size();
	}
	else
		index = 0;
	return false;
}

#pragma optimize("", on)

#pragma code_seg()

// submitted: noratheexplora
