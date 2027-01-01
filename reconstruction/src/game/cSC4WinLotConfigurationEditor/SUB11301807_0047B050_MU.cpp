#include "cGZWinGrid.h"
#include "cSC4WinLotConfigurationEditor.h"

uint32_t RZAtoUint32HexA(const char *text);   // 0x0090FCEF

#pragma code_seg(".text$0047B050")
int32_t cSC4WinLotConfigurationEditor::LotTextureSort(const cIGZWinGrid::CellData *lhs, const cIGZWinGrid::CellData *rhs)
{
	uint32_t left = RZAtoUint32HexA(static_cast<cRZString *>(lhs->value)->c_str());
	uint32_t right = RZAtoUint32HexA(static_cast<cRZString *>(rhs->value)->c_str());
	int32_t difference = (left & 0xf000) - (right & 0xf000);
	if (difference)
		return difference;
	return right < left ? 1 : -1;
}
#pragma code_seg()
