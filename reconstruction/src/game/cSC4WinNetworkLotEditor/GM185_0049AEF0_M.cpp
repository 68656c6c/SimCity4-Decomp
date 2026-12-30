#include <string>
#include "cRZString.h"

void GetPluginDirectory_0049AEF0(cRZString &path);   // 0x00602230

class cSC4WinNetworkLotEditor_0049AEF0
{
public:
	void GetDefaultPath(cRZString &path);
};

#pragma code_seg(".text$0049AEF0")
void cSC4WinNetworkLotEditor_0049AEF0::GetDefaultPath(cRZString &path)
{
	GetPluginDirectory_0049AEF0(path);
	path.append("Exemplar");
	path.push_back('\\');
	path.append("Networks");
	path.push_back('\\');
	path.append("Lots");
	path.push_back('\\');
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
