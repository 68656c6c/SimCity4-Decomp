// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include <vector>
#include "cRZAutoRefCount.h"

#include <string>
#include "cIGZString.h"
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
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cFileBrowserField.h"
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#pragma warning(disable: 4716)

// ---- cGZWinFileBrowser (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

#pragma code_seg(".text$009A0260")
bool cGZWinFileBrowser::SetFileListLayout3(uint32_t a, uint32_t b, uint32_t c)
{
	uint32_t order[3];
	order[0] = a;
	order[1] = b;
	order[2] = c;
	return SetFileListLayout2(order, 3);
}

#pragma code_seg(".text$009A028A")
bool cGZWinFileBrowser::GetFileListLayout2(uint32_t *order, uint32_t *count)
{
	if (*count > columnCount)
		*count = columnCount;
	uint32_t i = 0;
	uint32_t j = 0;
	const cFileListColumn *column = columns;
	if (j < *count)
	{
		do
		{
			if ((uint32_t)column->order == j)
				order[j++] = i;
			++i;
			++column;
		} while (j < *count);
	}
	for (; j < *count; ++j)
		order[j] = 5;
	return true;
}

#pragma code_seg(".text$009A02D3")
bool cGZWinFileBrowser::GetFileListLayout3(uint32_t *a, uint32_t *b, uint32_t *c)
{
	uint32_t order[3];
	uint32_t count = 3;
	order[0] = 5;
	order[1] = 5;
	order[2] = 5;
	GetFileListLayout2(order, &count);
	*a = order[0];
	*b = order[1];
	*c = order[2];
	return true;
}

#pragma code_seg(".text$009A0809")
uint32_t cGZWinFileBrowser::GetBackgroundColor()
{
	return RZGetGraphicSystem()->ConvertRGBValueToNative(reinterpret_cast<uint8_t *>(&bgColor)[2], reinterpret_cast<uint8_t *>(&bgColor)[2], reinterpret_cast<uint8_t *>(&bgColor)[2]);
}


struct cBrowserEntryA
{
	~cBrowserEntryA();   // 0x009A1DB8
};

#pragma code_seg(".text$009A2DA6")
bool cGZWinFileBrowser::Slot105()
{
	std::list<cRZString *> &list = *reinterpret_cast<std::list<cRZString *> *>(reinterpret_cast<char *>(this) + 0x158);
	for (std::list<cRZString *>::iterator it = list.begin(); it != list.end(); ++it)
	{
		cRZString *s = *it;
		if (s)
		{
			s->cRZString::~cRZString();
			::operator delete(s);
		}
	}
	list.clear();
	return true;
}

#pragma code_seg(".text$009A2EC7")
bool cGZWinFileBrowser::Slot104()
{
	for (uint32_t *p = listStart; p != listFinish; ++p)
	{
		cBrowserEntryA *e = reinterpret_cast<cBrowserEntryA *>(*p);
		if (e)
		{
			e->~cBrowserEntryA();
			::operator delete(e);
		}
	}
	std::vector<cBrowserEntryA *> &v = *reinterpret_cast<std::vector<cBrowserEntryA *> *>(&listStart);
	v.erase(v.begin(), v.end());
	return true;
}

#pragma code_seg()
