#include <string>
#include "cSC4WinLotConfigurationEditor.h"

void GetPluginDirectory_0047EFF0(cRZString &path);   // 0x00602230

#pragma code_seg(".text$0047EFF0")
void cSC4WinLotConfigurationEditor::GetDefaultPath(cRZString &path)
{
	GetPluginDirectory_0047EFF0(path);
	path.append("Exemplar");
	path.push_back('\\');
	path.append("Lot Templates");
	path.push_back('\\');
}
#pragma code_seg()
