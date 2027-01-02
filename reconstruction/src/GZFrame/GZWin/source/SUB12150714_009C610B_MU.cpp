// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

template <class T>
class cRZAutoRefCountA_009C610B : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C610B &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

// ---- cGZWinLineInput (name from the registry: "GZWinLineInput" = class
// 0x21335C5A, interface id 0x21335C59 at +0xD8; names inferred). A single-line

struct cTmpStr_009C610B
{
	cTmpStr_009C610B(const char *s);   // 0x00408480
	void *vp;
	std::string str;
	uint32_t refCount;
	~cTmpStr_009C610B() { vp = (void *)0xA80810; }
};

int __cdecl Fn009106A9_009C610B(const char *text, uint32_t length, int encoding);   // 0x009106A9

struct cTmpStr2_009C610B
{
	cTmpStr2_009C610B(const char *s, uint32_t n);   // 0x0044ABE0
	void *vp;
	std::string str;
	uint32_t refCount;
};

#pragma code_seg(".text$009C610B")
int32_t cGZWinLineInput::FindTextIndexFromCursorLocation(int32_t x)
{
	int32_t prevWidth = 0;
	int32_t count = 0;
	int32_t step = 0;
	int32_t remain = text.size() - scroll;
	x -= gutters[0];
	if (x <= 0)
		return scroll;
	while (count < remain)
	{
		int32_t width = font->GetStringWidth(&text[scroll], count);
		if (width > x)
		{
			if (width - x < x - prevWidth)
				return scroll + count;
			return scroll - step + count;
		}
		prevWidth = width;
		step = Fn009106A9_009C610B(text.begin() + scroll + count, text.size() - scroll - count, encoding);
		count += step;
	}
	return text.size();
}
#pragma code_seg()
