#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$004838C0")
bool cSC4WinLotConfigurationEditor::DoSelectLotBaseTexturesUI(std::vector<uint32_t> &chosen, std::vector<uint32_t> *current)
{
	std::vector<uint32_t> types;
	GetAllLotBaseTextureTypes(types);
	return DoSelectTexturesUI(chosen, current, LotTextureSort);
}
#pragma code_seg()
