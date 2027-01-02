// flags: o1
#include "cGZWinGrid.h"
#include "cIGZWinTextEdit.h"

#include <string>
struct cStrHolder { void *vptr; std::string s; };
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg()
#pragma code_seg(".text$009AA813")
bool cGZWinGrid::GetCellTextValue(int32_t a, int32_t b, cIGZString &out)
{
	CellData **entry;
	if (cells.GetCellPtr(a, b, &entry) && (*entry)->type == 2)
	{
		cStrHolder *text = reinterpret_cast<cStrHolder *>((*entry)->value);
		out.FromChar(text->s.c_str(), (uint32_t)text->s.size());
		return true;
	}
	cIGZWin *window = 0;
	if (GetCellWindow(a, b, &window))
	{
		cIGZWinTextEdit *textEdit = 0;
		if (window->QueryInterface(0x231A1C57, reinterpret_cast<void **>(&textEdit)))
		{
			textEdit->GetText(out);
			textEdit->Release();
			return true;
		}
	}
	return false;
}
#pragma code_seg()
