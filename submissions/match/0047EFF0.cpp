#include <string>

class cIGZString_0047EFF0
{
	void *vtable;
};

class cRZString_0047EFF0 : public cIGZString_0047EFF0, public std::string
{
	int refCount;
};

void GetPluginDirectory_0047EFF0(cRZString_0047EFF0 &path);   // 0x00602230

class cEditor_0047EFF0
{
public:
	void GetDefaultPath(cRZString_0047EFF0 &path);
};

#pragma code_seg(".text$0047EFF0")
void cEditor_0047EFF0::GetDefaultPath(cRZString_0047EFF0 &path)
{
	GetPluginDirectory_0047EFF0(path);
	path.append("Exemplar");
	path.push_back('\\');
	path.append("Lot Templates");
	path.push_back('\\');
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/cSC4WinLotConfigurationEditor/PRM_0047EFF0_MU.cpp
// replaces-volatile: real std::string appends
