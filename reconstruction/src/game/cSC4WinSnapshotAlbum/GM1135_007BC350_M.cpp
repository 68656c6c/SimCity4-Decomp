#include <time.h>
#include "cGZWinListBox.h"
#include "cIGZBuffer.h"
#include "cIGZVariant.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinMgr.h"
#include "cIGZWinText.h"
#include "cIGZWinTextEdit.h"
#include "cISC4App.h"
#include "cRZAutoRefCount.h"
#include "cSC4WinSnapshotAlbum.h"
#include "cSLBuffer.h"
#include "cWinBMPView.h"

cIGZWinCtrlMgr *RZGetWinCtrlMgr_00913C72();   // 0x00913C72, RZ::WCM() in the Mac builds

class cIGZCursorManager   // only the slot that is used here
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void vfn_0x18();
	virtual void vfn_0x1c();
	virtual void vfn_0x20();
	virtual void vfn_0x24();
	virtual void vfn_0x28();
	virtual void vfn_0x2c(bool value);
};
cIGZVariant *SC4GetExemplarProperty_005F95E0(uint32_t group, uint32_t instance, uint32_t property);   // 0x005F95E0
cIGZWinMgr *RZGetWinMgr_00913C46();   // 0x00913C46
extern cISC4App *DAT_00b43c94;

#pragma code_seg(".text$007BC350")
bool cSC4WinSnapshotAlbum::on_init(cIGZWin *albumWindow)
{
	if (!albumWindow)
		return false;
	if (!initialized)
	{
		cIGZWinCtrlMgr *controlManager = RZGetWinCtrlMgr_00913C72();
		cRZAutoRefCount<cIGZWin> child(albumWindow->GetChildWindowFromIDRecursive(0x6a8cd21f));
		child->SetNotificationTarget(window);
		child = albumWindow->GetChildWindowFromIDRecursive(0xaa8cd25d);
		child->SetNotificationTarget(window);
		child = albumWindow->GetChildWindowFromIDRecursive(0xaa8cd14a);
		child->SetNotificationTarget(window);
		child = albumWindow->GetChildWindowFromIDRecursive(0xaa8cd139);
		child->SetNotificationTarget(window);
		child = albumWindow->GetChildWindowFromIDRecursive(0x4a8cd356);
		child->SetNotificationTarget(window);
		child = albumWindow->GetChildWindowFromIDRecursive(0x4a8cd355);
		child->SetNotificationTarget(window);
		child = albumWindow->GetChildWindowFromIDRecursive(0x6a8cd222);
		child->SetNotificationTarget(window);
		child = albumWindow->GetChildWindowFromIDRecursive(0x8a8cc775);
		child->SetNotificationTarget(window);
		albumWindow->GetChildWindowFromIDRecursive(0x8a8cc775)->QueryInterface(0x4132242b, reinterpret_cast<void **>(&albumList));
		albumWindow->GetChildWindowFromIDRecursive(0xaa8cc64e)->QueryInterface(0x231a1c57, reinterpret_cast<void **>(&informationText));
		albumWindow->GetChildWindowFromIDRecursive(0x8a8cc773)->QueryInterface(0x231a1c57, reinterpret_cast<void **>(&descriptionText));
		albumWindow->GetChildWindowFromIDRecursive(0x4a8cd34e)->QueryInterface(0x212cdc1f, reinterpret_cast<void **>(&imageCountText));
		albumWindow->GetChildWindowFromIDRecursive(0x4a8cd356)->QueryInterface(0x8810, reinterpret_cast<void **>(&sizeButton));
		cSLBuffer buffer(0x856ddbac, 0x1abe787d, 0x2558a4cb, 1, false);
		cRZAutoRefCount<cIGZWin> smallPart(albumWindow->GetChildWindowFromIDRecursive(0x0a8cd3ff));
		field_0x14 = buffer.mBuffer;
		if (field_0x14)
			field_0x14->AddRef();
		picture = new cWinBMPViewGVExtra;
		picture->AddRef();
		smallPart->ChildAdd(picture);
		picture->SetAlignment(cIWinBMPView::kAlignCenter);
		picture->SetShouldFitImageAtSizeIn(true);
		picture->SetArea(0x0c, 0x27, 0x130, 0x101);
		{
			cIGZWin *largeFrame = albumWindow->GetChildWindowFromIDRecursive(0x0a8cd401);
			cIGZWin *smallFrame = albumWindow->GetChildWindowFromIDRecursive(0x0a8cd400);
			picture->SetAreas(*smallFrame->GetArea(), *largeFrame->GetArea());
		}
		picture->SetZoomRangeMinMax(0.125f, 4.0f);
		picture->SetFillColor(controlManager->DefaultColor(0x88963fb4));
		picture->AsIGZWin()->SetFlag(0x200000, true);
		picture->SetSizeInOut(false);
		picture->SetSizeInOut(true);
		field_0xb4 = time(0);
		cIGZVariant *property = SC4GetExemplarProperty_005F95E0(0x7a4a8458, 0xaa2f5dcf, 0x6a2f5dd3);
		if (property)
			field_0xb4 = property->AsUint32();
		if (albumRoot.empty())
			DAT_00b43c94->GetAlbumDirectory(albumRoot);
		{
			bool changed;
			update_list_of_album_directories(changed, false);
		}
		SetInitialFile();
		cIGZCursorManager *cursorManager = RZGetWinMgr_00913C46()->GetCursorManager();
		cursorManager->vfn_0x2c(true);
		initialized = true;
	}
	return true;
}
#pragma code_seg()
