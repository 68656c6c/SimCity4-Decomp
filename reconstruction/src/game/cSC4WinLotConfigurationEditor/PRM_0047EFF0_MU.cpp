#include <string>
#include "cRZString.h"

void GetPluginDirectory_0047EFF0(cRZString &path);   // 0x00602230

class cSC4WinLotConfigurationEditor_0047EFF0
{
public:
	void GetDefaultPath(cRZString &path);
};

#pragma code_seg(".text$0047EFF0")
void cSC4WinLotConfigurationEditor_0047EFF0::GetDefaultPath(cRZString &path)
{
	GetPluginDirectory_0047EFF0(path);
	path.append("Exemplar");
	path.push_back('\\');
	path.append("Lot Templates");
	path.push_back('\\');
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
