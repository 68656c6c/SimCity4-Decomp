// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over a
// cIGZWin interface of 151 slots. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does; the rest are numbered.
// Overloaded interface methods get distinct names here (MSVC would group
// overloads, which the numbered layout must not do).
#include <list>
#include <map>
#include "gzcom.h"
#include "cRZAutoRefCount.h"

#include <string>
#include "cRZString.h"
#include "cGZMessage.h"
#include "cRZRect.h"
#include "cIGZWinGrid.h"
#include "cIGZWinMessageFilter.h"
#include "cFileListColumn.h"
#include "cGZWinFileBrowser.h"
#include "cIGZWinCombo.h"

// (a packed colour, opaque white unless set)
struct cRZColor32
{
	cRZColor32() : value(0xFFFFFFFF) {}
	operator uint32_t() const { return value; }
	cRZColor32 &operator=(uint32_t v) { value = v; return *this; }
	uint32_t value;
};

class cIGZKeyboard;
class cIGZVariant;

typedef bool (*EnumChildrenCallback)(cIGZWin *parent, uint32_t id, void *object, void *context);
typedef bool (*SortChildrenCallback)(cIGZWin *a, cIGZWin *b, void *context);
typedef bool (*EnumParamsCallback)(cIGZWin *win, uint32_t key, cIGZVariant *value, void *context);

// the children, with a count of walks in progress: a list replaced while it

class cIGZWinSurface;
class cIGZCursor;
class cIGZCursorManager;
class cIGZWinMgr;
class cIGZWinKeyAccelerator;

class cIGZWinDraw;
class cIGZBuffer;

class cIGZFont;

// (the file browser's child controls, by the slots used here)
template <int N> struct cSlotTag {};
template <int N> struct cUnusedSlots : cUnusedSlots<N - 1>
{
	virtual void Unused(cSlotTag<N>) = 0;
};
template <> struct cUnusedSlots<0> {};

struct cIGZWinControl : cUnusedSlots<5>
{
	virtual cIGZWin *AsIGZWin() = 0;                                        // slot 5
};

// Handles the messages of the browser's child controls; everything goes on to the window class.
// 0xBAA55D50 is the closed drive list (one row), 0xBAA55D51 the dropped-down one, 0xBAA55D55 the file list.
// PullDriveListDown opens the dropped-down drive list, Slot99 closes it, HandleDriveListClick goes to the drive of a row.
#pragma code_seg(".text$009A0ACC")
bool  cGZWinFileBrowser::DoMessage(cGZMessage &msg)
{
	switch (msg.type)
	{
	case 3:
		if (msg.data1 == 0x287259F6)
		{
			if (msg.data2 == 0xBAA55D52)
				PullDriveListDown();
			else if (msg.data2 == 0xBAA55D53)
				Slot30();
			else if (msg.data2 == 0xBAA55D54)
				CreateNewDirectory();
			// codegen-only: two branches with the same call instead of one test with ||; known only from the bytes
			else if (msg.data2 == 0xBAA55D58)
				SendMsg(notificationTarget, msg);
			else if (msg.data2 == 0xBAA55D59)
				SendMsg(notificationTarget, msg);
		}
		else if (msg.data1 == 0xE8711255 && msg.data2 == 0xBAA55D57)
		{
			uint32_t index = filterCombo->GetSelection();
			if (currentFilterSet != index)
				SetCurrentFilterSet(index);
		}
		break;

	case 0x9A1552D2:
		if (reinterpret_cast<cIGZWinControl *>(msg.data1)->AsIGZWin()->GetID() == 0xBAA55D55)
		{
			uint32_t column = reinterpret_cast<cGZMessage *>(msg.data2)->data1;
			if (column != selectedRow)
				HandleSelectionChange(column);
		}
		break;

	case 0x9A1552D3:
	{
		cIGZWinControl *control = reinterpret_cast<cIGZWinControl *>(msg.data1);
		if (control->AsIGZWin()->GetID() == 0xBAA55D51)
		{
			cGZMessage *input = reinterpret_cast<cGZMessage *>(msg.data2);
			if (input->type == 5)
				HandleDriveListClick(input->data2);
			Slot99();
			break;   // codegen-only: not an else branch; known only from the bytes
		}
		if (control->AsIGZWin()->GetID() == 0xBAA55D50)
		{
			driveGrid->ClearSelection();
			PullDriveListDown();
		}
		break;
	}

	case 0x9A1552D4:
		if (reinterpret_cast<cIGZWinControl *>(msg.data1)->AsIGZWin()->GetID() == 0xBAA55D55)
		{
			cGZMessage *input = reinterpret_cast<cGZMessage *>(msg.data2);
			if (input->type == 5)
			{
				HandleSelectionDoubleClick(input->data2);
				Slot100(input->data2);
			}
		}
		break;

	case 0x9A1552D5:
	{
		cIGZWinControl *control = reinterpret_cast<cIGZWinControl *>(msg.data1);
		if (control->AsIGZWin()->GetID() == 0xBAA55D51)
		{
			// codegen-only: the nesting of the two key tests; known only from the bytes
			if (msg.data2 != 0xD)           // not Enter
			{
				if (msg.data2 != 0x1B)      // nor Escape
					break;
			}
			else
			{
				int32_t column, row;
				reinterpret_cast<cIGZWinGrid *>(control)->GetSelection(column, row);
				HandleDriveListClick(row);
			}
			Slot99();
		}
		break;
	}

	case 0x9A1552D7:
		if (reinterpret_cast<cIGZWinControl *>(msg.data1)->AsIGZWin()->GetID() == 0xBAA55D51)
			Slot99();
		break;

	case 0x9B1552D8:
		if (msg.data1 == (uint32_t)nameEdit)
		{
			Selection selection;
			GetSelectionInternal(&selection);
			uint32_t id = GetID();   // codegen-only: read before the message is made; known only from the bytes
			cGZMessage notification;
			notification.data3 = 0;
			notification.data1 = id;
			notification.type = 0x7ABE7203;
			notification.data2 = (uint32_t)&selection;
			SendMsg(notificationTarget, notification);
		}
		break;
	}
	return cGZWin::DoMessage(msg);
}
#pragma code_seg()
