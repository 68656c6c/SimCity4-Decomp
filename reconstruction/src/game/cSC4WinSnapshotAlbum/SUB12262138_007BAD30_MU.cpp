#include "cIGZBuffer.h"
#include "cIGZWin.h"
#include "cIGZWinBtn.h"
#include "cIGZWinText.h"
#include "cIGZWinTextEdit.h"
#include "cGZWinListBox.h"
#include "cRZAutoRefCount.h"
#include "cSC4WinSnapshotAlbum.h"
#include "cWinBMPView.h"

// A list of windows, see Remove(). Names are ours.
class cWindowStack_007BAD30
{
public:
	virtual void vfn_0x00();
	virtual void vfn_0x04();
	virtual void vfn_0x08();
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual void vfn_0x14();
	virtual void Remove(cIGZWin *window);   // +0x18
};
extern cWindowStack_007BAD30 *DAT_00b43ce0_007BAD30;

template <class T> inline void ReleaseAndClear_007BAD30(T *&object)
{
	if (object)
	{
		object->Release();
		object = 0;
	}
}

#pragma code_seg(".text$007BAD30")
bool cSC4WinSnapshotAlbum::on_shutdown(cIGZWin *)
{
	if (initialized)
	{
		initialized = false;
		images.clear();
		albumDirectories.clear();
		cRZAutoRefCount<cIGZWin> part(window->GetChildWindowFromIDRecursive(0x0a8cd3ff));
		DAT_00b43ce0_007BAD30->Remove(part);
		part = window->GetChildWindowFromIDRecursive(0x0a8cd3ef);
		DAT_00b43ce0_007BAD30->Remove(part);
		ReleaseAndClear_007BAD30(window);
		ReleaseAndClear_007BAD30(noImage);
		ReleaseAndClear_007BAD30(field_0x14);
		ReleaseAndClear_007BAD30(field_0x18);
		ReleaseAndClear_007BAD30(field_0x1c);
		ReleaseAndClear_007BAD30(picture);
		ReleaseAndClear_007BAD30(albumList);
		ReleaseAndClear_007BAD30(informationText);
		ReleaseAndClear_007BAD30(imageCountText);
		ReleaseAndClear_007BAD30(descriptionText);
		ReleaseAndClear_007BAD30(field_0x34);
		ReleaseAndClear_007BAD30(sizeButton);
	}
	return true;
}
#pragma code_seg()
