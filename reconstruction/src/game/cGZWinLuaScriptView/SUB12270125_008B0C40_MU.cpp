// codegen-only: plain form tested alone (rel 0.012, extra vtable stores). The root interface has no vtable stores in this object.
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

class cIPauseText_008B0C40
{
public:
	virtual void vfn_0x00_008B0C40(); virtual void vfn_0x04_008B0C40(); virtual void vfn_0x08_008B0C40(); virtual void vfn_0x0c_008B0C40();
	virtual void SetText(const cRZString &text);   // +0x10
};

// Lua debugger window (neighbours 008B0A90 and 008B0CD0).
class cLuaDebugWindow_008B0C40
{
public:
	void SetPaused(int paused);
	void SetStatusText_008B0C40(const cRZString &text) { mpStatusText->SetText(text); }

private:
	char pad_0x000[0x134];
	cIPauseText_008B0C40 *mpStatusText;   // +0x134
	char pad_0x138[0x154 - 0x138];
	int mPaused;                 // +0x154
};

#pragma code_seg(".text$008B0C40")
void cLuaDebugWindow_008B0C40::SetPaused(int paused)
{
	mPaused = paused;
	if (paused)
		SetStatusText_008B0C40(cRZString("Paused"));
	else
		SetStatusText_008B0C40(cRZString());
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
