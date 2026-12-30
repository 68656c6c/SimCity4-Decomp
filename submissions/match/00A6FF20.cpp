// The two objects whose constructors register the game's Lua functions (LuaExtensions.cpp).
class cLUAExtensionsCollector
{
public:
	cLUAExtensionsCollector();     // 0x0040B8D0
};

class cLUAExtensionsCollectorUI
{
public:
	cLUAExtensionsCollectorUI();   // 0x0040CAB0
};

#pragma code_seg(".text$00A6FF20")
__declspec(selectany) cLUAExtensionsCollector gLUAExtensionsCollector;       // 0x00B207D8
#pragma code_seg()

#pragma code_seg(".text$00A6FF30")
__declspec(selectany) cLUAExtensionsCollectorUI gLUAExtensionsCollectorUI;   // 0x00B207D9
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
