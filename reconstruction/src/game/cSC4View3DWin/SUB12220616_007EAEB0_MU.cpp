#include <stddef.h>
#include "cRZRect.h"
#include "cGZPersistResourceKey.h"
#include "cIGZBuffer.h"
#include "cISC4City.h"
#include "cISC4TutorialSystem.h"
#include "cSC4View3DWin.h"

class cSLBuffer_007EAEB0   // (layout as in the integrated constructor at 0x00602B00)
{
public:
	cSLBuffer_007EAEB0(const cGZPersistResourceKey &key, int32_t colorType, bool);   // 0x00602B00
	~cSLBuffer_007EAEB0();                                                            // 0x00602BE0
	int field_0x00;
	cIGZBuffer *buffer;           // +0x04
	char pad_0x08[0x28];
};

void *AllocateItem_007EAEB0(size_t size);   // 0x005E55E0

// cSC4WinCalloutBox (table 0x00AB69D0, 21 slots), 0x1b4 bytes
class cSC4WinCalloutBox_007EAEB0
{
public:
	void *operator new(size_t size) { return AllocateItem_007EAEB0(size); }
	cSC4WinCalloutBox_007EAEB0();                     // 0x00799DD0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *AsIGZWin();
	virtual void SetBackgroundImage(cIGZBuffer *image, int, int);
	virtual cIGZBuffer *GetBackgroundImage();         // the name is ours
	virtual void SetTitle(const cIGZString &title);
	virtual const cIGZString &GetTitle();             // the name is ours
	virtual void SetText(const cIGZString &text);
	virtual const cIGZString &GetText() const;
	virtual void SetTitleFontStyle(uint32_t style);
	virtual void SetTextFontStyle(uint32_t style);
	virtual void SetIcon(cIGZBuffer *icon);
	virtual void vfn_0x34();
	virtual void SetIconMeter(cIGZBuffer *image, uint32_t, float);
	virtual void SetPointOfInterest(const cRZPoint &point);
	virtual void vfn_0x40();
	virtual void SetAvoidanceRect(const cRZRect &rect);
	virtual void vfn_0x48();
	virtual void vfn_0x4c(int);                       // sets what vfn_0x50 returns
	virtual int vfn_0x50();

	char pad_0x04[0x1b4 - 4];
};
// cSC4WinTertiaryMenuFrame (table 0x00AB6D04, 8 slots), 0x150 bytes
class cSC4WinTertiaryMenuFrame_007EAEB0
{
public:
	void *operator new(size_t size) { return AllocateItem_007EAEB0(size); }
	cSC4WinTertiaryMenuFrame_007EAEB0();              // 0x0079AFF0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual cIGZWin *AsIGZWin();
	virtual void SetBackgroundImage(cIGZBuffer *image, int, int, int, int, int, int, int);
	virtual void PositionFrame(int width, int height, int x, int y, int top, int bottom);
	virtual void GetContentArea(cRZRect &area);       // the name is ours

	char window[0x150 - 4];                           // +0x04, a cGZWin
};
// The window with the texts at the cursor is a callout box too: the code calls its slots 5 and 20.
inline cSC4WinCalloutBox_007EAEB0 *CursorBox(cIGZUnknown *window) { return reinterpret_cast<cSC4WinCalloutBox_007EAEB0 *>(window); }
// The interface of cSC4CatalogItem (table 0x00AB6FE4).
class cISC4CatalogItem_007EAEB0 : public cIGZUnknown
{
public:
	virtual const cIGZString *GetName();
	virtual const cIGZString *GetDescription();
	virtual int vfn_0x14();
	virtual cIGZUnknown *vfn_0x18();
	virtual uint32_t GetItemType();
	virtual uint32_t GetItemID();
	virtual bool GetEnabled();
};
// cSC4WinCatalogView (table 0x00AB6D28, 23 slots)
class cISC4WinCatalogView : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin();
	virtual bool AddItem(cISC4CatalogItem *item);
	virtual void vfn_0x14(int);
	virtual cISC4CatalogItem *GetItemByID(int id);
	virtual cISC4CatalogItem *GetHighlightedItem();
	virtual cISC4CatalogItem_007EAEB0 *GetSelectedItem();
	virtual uint32_t GetSelectedItemID();
	virtual void SelectItem(int id);                  // the name is ours
	virtual void Clear();
	virtual void SetItemSize(int width, int height, int spacing);
	virtual cRZPoint CalcPreferredSize(uint32_t rows);
	virtual uint32_t GetItemCount();
	virtual void vfn_0x3c(int);
	virtual void SetScrollPosition(int state);
	virtual int GetScrollPosition();                  // the name is ours
	virtual void SetEnabledAllItemsExceptItemWithID(uint32_t id, bool enabled);
	virtual void GetItemPositionByID(uint32_t id, int &x, int &y);
	virtual void MakeItemVisible(uint32_t id);
	virtual void vfn_0x54(int, int, int);
	virtual void SetCalloutBox(cSC4WinCalloutBox_007EAEB0 *box);   // the name is ours
};
extern cISC4City *gCity_007EAEB0;   // 0x00B43CEC

#pragma code_seg(".text$007EAEB0")
void cSC4View3DWin::InvokeTertiaryMenu(uint32_t menuID, cIGZWin *parent, uint32_t buttonID, cISC4WinCatalogView *menu,
	uint32_t frameImageID, CatalogState *state)
{
	if (tertiaryMenuID != 0)
	{
		if (tertiaryMenuID == menuID)
		{
			CloseTertiaryMenu();
			return;
		}
		CloseTertiaryMenu();
	}
	menu->SetItemSize(0x2c, 0x2c, 5);
	menu->AsIGZWin()->SetNotificationTarget(this);
	uint32_t rows = menu->GetItemCount();
	if (rows < 1)
		rows = 1;
	else if (rows > 8)
		rows = 8;
	if (GetH() <= 600 && rows > 6)
		rows = 6;
	cRZPoint size;
	size = menu->CalcPreferredSize(rows);
	cSC4WinCalloutBox_007EAEB0 *callout = new cSC4WinCalloutBox_007EAEB0;
	if (callout)
		callout->AddRef();
	callout->SetTextFontStyle(0xa85f1a83);
	callout->SetTitleFontStyle(0xe9c86c9d);
	callout->AsIGZWin()->HideWindow();
	callout->SetBackgroundImage(CursorBox(cursorTextWindow)->GetBackgroundImage(), 8, 5);
	callout->vfn_0x4c(CursorBox(cursorTextWindow)->vfn_0x50());
	menu->SetCalloutBox(callout);
	RemoveAllViewInputControls(false);
	{
		cIGZWin *button = parent->GetChildWindowFromID(buttonID);
		int x = button->GetW() / 2 + button->GetL() + parent->GetL();
		int y = button->GetH() / 2 + button->GetT() + parent->GetT();
		int bottom = mainWindow->GetT();
		cSLBuffer_007EAEB0 frameImage(cGZPersistResourceKey(0x856ddbac, 0x46a006b0, frameImageID), 1, false);
		cIGZBuffer *image = frameImage.buffer;
		cSC4WinTertiaryMenuFrame_007EAEB0 *frame = new cSC4WinTertiaryMenuFrame_007EAEB0;
		if (frame)
			frame->AddRef();
		cIGZWin *frameWindow = reinterpret_cast<cIGZWin *>(&frame->window);
		frameWindow->SetID(0x8a6e61e0);
		ChildAdd(frame->AsIGZWin());
		frame->SetBackgroundImage(image, 0x35, 0x19, 0x50, 0x35, 4, 0x1b, 0x1d);
		frame->PositionFrame(size.x, size.y, x, y, 10, bottom - 10);
		frameWindow->PullToFront();
		frameWindow->ShowWindow();
		tertiaryMenuWindow = frameWindow;
		frameWindow->AddRef();
		tertiaryMenuID = menuID;
		cRZRect area;
		frame->GetContentArea(area);
		menu->AsIGZWin()->SetArea(area);
		menu->AsIGZWin()->SetID(0x8a2cad8b);
		frameWindow->ChildAdd(menu->AsIGZWin());
		frameWindow->SetNotificationTarget(menu->AsIGZWin());
		bool handled = false;
		if (gCity_007EAEB0)
		{
			cISC4TutorialSystem *tutorial = gCity_007EAEB0->GetTutorialSystem();
			if (tutorial && tutorial->IsTutorial())
			{
				tutorial->HandleCatalogMenu(menu);
				handled = true;
			}
		}
		tertiaryMenuState = state;
		if (state)
		{
			menu->SetScrollPosition(state->scroll);
			menu->SelectItem(state->selection);
			if (!handled && state->selection)
			{
				cISC4CatalogItem_007EAEB0 *item = menu->GetSelectedItem();
				uint32_t type = item->GetItemType();
				uint32_t instance = item->GetItemID();
				if (item->GetEnabled() && !IsItemActive(type, instance))
					InvokeCatalogItemCommand(type, instance, false);
				else
					menu->SelectItem(0);
			}
		}
		frame->Release();
	}
	callout->Release();
}
#pragma code_seg()
