// flags: o1
#include "cGZWinGrid.h"

// (an object that can copy its text out: slot 45)
class cIGZTextSource : public cIGZUnknown
{
public:
	virtual void Unused03() = 0; virtual void Unused04() = 0; virtual void Unused05() = 0;
	virtual void Unused06() = 0; virtual void Unused07() = 0; virtual void Unused08() = 0;
	virtual void Unused09() = 0; virtual void Unused10() = 0; virtual void Unused11() = 0;
	virtual void Unused12() = 0; virtual void Unused13() = 0; virtual void Unused14() = 0;
	virtual void Unused15() = 0; virtual void Unused16() = 0; virtual void Unused17() = 0;
	virtual void Unused18() = 0; virtual void Unused19() = 0; virtual void Unused20() = 0;
	virtual void Unused21() = 0; virtual void Unused22() = 0; virtual void Unused23() = 0;
	virtual void Unused24() = 0; virtual void Unused25() = 0; virtual void Unused26() = 0;
	virtual void Unused27() = 0; virtual void Unused28() = 0; virtual void Unused29() = 0;
	virtual void Unused30() = 0; virtual void Unused31() = 0; virtual void Unused32() = 0;
	virtual void Unused33() = 0; virtual void Unused34() = 0; virtual void Unused35() = 0;
	virtual void Unused36() = 0; virtual void Unused37() = 0; virtual void Unused38() = 0;
	virtual void Unused39() = 0; virtual void Unused40() = 0; virtual void Unused41() = 0;
	virtual void Unused42() = 0; virtual void Unused43() = 0; virtual void Unused44() = 0;
	virtual void GetText(cIGZString &out) = 0;   // slot 45
};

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
		cIGZTextSource *source = 0;
		if (window->QueryInterface(0x231A1C57, reinterpret_cast<void **>(&source)))
		{
			source->GetText(out);
			source->Release();
			return true;
		}
	}
	return false;
}
#pragma code_seg()
