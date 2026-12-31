// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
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
#include "cRZTimer.h"
#include "models/RZSysServPtr.h"
#include "cIGZFont.h"
#include "cIGZWinSpinner.h"
#include "cIGZFontService.h"
#include "cGZWinSpinner.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#pragma warning(disable: 4716)

// ---- cGZWinSpinner (name from the Mac build symbols and the interface ID
// 0x612CE0C3 = cIGZWinSpinner): a number field with up/down buttons. Second
// base cIGZWinSpinner at +0xD8. Interface methods are numbered by vtable slot.

struct cFontColor_009C54A2
{
	cFontColor_009C54A2() : value(0xFF000000) {}
	uint32_t value;
};

template <class T>
class cRZAutoRefCountA_009C54A2 : public cRZAutoRefCount<T>
{
public:
	cRZAutoRefCountA_009C54A2 &Assign(T *obj);   // 0x005447B0 (shared by all instances)
};

#pragma code_seg(".text$009C54A2")
void cGZWinSpinner::SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom)
{
	int32_t width = right - left;
	int32_t height = bottom - top;
	if (buttonImage)
	{
		int32_t minWidth, minHeight;
		if (spinnerType == 0)
		{
			minHeight = buttonHeight * 2;
			minWidth = buttonWidth;
		}
		else
		{
			minWidth = buttonWidth + gutterX * 2;
			minHeight = lineHeight + gutterY * 2;
			if (buttonHeight * 2 > minHeight)
				minHeight = buttonHeight * 2;
		}
		if (width < minWidth)
			width = minWidth;
		if (height < minHeight)
			height = minHeight;
	}
	else if (spinnerType == 0)
	{
		int32_t minSize = minButtonWidth;
		if (width < minSize)
			width = minSize;
		if (height < minSize)
			height = minSize;
		buttonHeight = height / 2;
		buttonWidth = width;
	}
	else
	{
		int32_t minHeight = lineHeight + gutterY * 2;
		int32_t minWidth = minButtonWidth + gutterX * 2;
		if (height < minHeight)
			height = minHeight;
		if (width < minWidth)
			width = minWidth;
		buttonWidth = buttonHeight = height / 2;
		if (buttonWidth < minButtonWidth)
			buttonWidth = minButtonWidth;
		else if (buttonWidth > maxButtonWidth)
			buttonWidth = maxButtonWidth;
	}
	cRZRect area(left, top, left + width, top + height);
	const cRZRect *current = GetArea();   // (the call comes before the push of the comparison's argument)
	if (!(*current == area))
	{
		cGZWin::SetArea(left, top, area.right, area.bottom);
		InvalidateSelfAndParents();
	}
}
#pragma code_seg()
