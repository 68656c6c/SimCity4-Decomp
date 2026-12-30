#include <string>

class cIGZString_0049AEF0
{
	void *vtable;
};

class cRZString_0049AEF0 : public cIGZString_0049AEF0, public std::string
{
	int refCount;
};

void GetPluginDirectory_0049AEF0(cRZString_0049AEF0 &path);   // 0x00602230

class cEditor_0049AEF0
{
public:
	void GetDefaultPath(cRZString_0049AEF0 &path);
};

#pragma code_seg(".text$0049AEF0")
void cEditor_0049AEF0::GetDefaultPath(cRZString_0049AEF0 &path)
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
// replaces: src/game/cSC4WinNetworkLotEditor/GM185_0049AEF0_M.cpp
// replaces-volatile: real std::string appends
