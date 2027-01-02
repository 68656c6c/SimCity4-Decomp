// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <stdlib.h>
#include <list>
#include <map>
#include <string>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cRZVariant.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cGZWinListBox.h"
#include "cIGZWinLineInput.h"
#include "cGZWinLineInput.h"

// cIGZString: the GZCOM string interface (method order as in Scion; MSVC lays
// out each overload group in reverse).

// cRZString: the framework's cIGZString implementation over an STLport string.
// Layout (from the inline constructors in game code): cIGZString vptr
// (vtable 0x00A80810), the string at +4, the reference count at +0x10.

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

template <class T>
class cRZAutoRefCountA_009C69E0 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C69E0 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// ---- cGZWinLineInput (name from the registry: "GZWinLineInput" = class
// 0x21335C5A, interface id 0x21335C59 at +0xD8; names inferred). A single-line

struct cTmpStr_009C69E0
{
	cTmpStr_009C69E0(const char *s);   // 0x00408480
	void *vp;
	std::string str;
	uint32_t refCount;
	~cTmpStr_009C69E0() { vp = (void *)0xA80810; }
};

#pragma code_seg(".text$009C69E0")
void cGZWinLineInput::draw_text(int32_t x, int32_t y, uint32_t pos, uint32_t n, uint32_t colorIndex)
{
	uint32_t color = fontColors[colorIndex];
	if (color != 0xDEADBEEF)
	{
		cRZString tmp_009C69E0(text.data() + pos, n);
		font->DrawTextLine(member68, x, y, tmp_009C69E0.data(), tmp_009C69E0.size(), color, 0x8000000, 0, 0);
	}
	else
		font->DrawTextLine(member68, x, y, text.data() + pos, n, 0x8000000, 0x8000000, 0, 0);
}

#pragma code_seg()
