#include "cGZPersistResourceKey.h"
#include "cIGZWin.h"
#include "cIGZWinGen.h"
#include "cSC4WinSnapshotAlbum.h"

bool SC4CreateWindowFromScript_007BCE40(const cGZPersistResourceKey &key, cIGZWin *parent, uint32_t windowID, uint32_t interfaceID, void **result);   // 0x005F9480

#pragma code_seg(".text$007BCE40")
bool cSC4WinSnapshotAlbum::CreateSnapshotAlbumWindow(cIGZWin *&createdWindow)
{
	createdWindow = 0;
	cGZPersistResourceKey key(0, 0x96a006b0, 0x4a8cc5ea);
	SC4CreateWindowFromScript_007BCE40(key, 0, 0x0a8cd3ee, 0x5386d516, reinterpret_cast<void **>(&windowGen));
	createdWindow = windowGen->AsIGZWin();
	// Both parts, for the large picture and for the small one, go to the middle of the parent window.
	cIGZWin *part = createdWindow->GetChildWindowFromIDRecursive(0x0a8cd3ef);
	int32_t partWidth = part->GetW();
	int32_t partHeight = part->GetH();
	cIGZWin *parent = createdWindow->GetParentWin();
	int32_t width, height;
	width = parent ? parent->GetW() : 640;
	height = parent ? parent->GetH() : 480;
	createdWindow->GZWinMoveTo(0, 0);
	createdWindow->SetW(width);
	createdWindow->SetH(height);
	part->GZWinMoveTo(static_cast<uint32_t>(width - partWidth) >> 1, static_cast<uint32_t>(height - partHeight) >> 1);
	part = createdWindow->GetChildWindowFromIDRecursive(0x0a8cd3ff);
	partWidth = part->GetW();
	partHeight = part->GetH();
	part->GZWinMoveTo(static_cast<uint32_t>(width - partWidth) >> 1, static_cast<uint32_t>(height - partHeight) >> 1);
	windowGen->SetWinProc(this);
	window = createdWindow;
	window->AddRef();
	on_init(createdWindow);
	return true;
}
