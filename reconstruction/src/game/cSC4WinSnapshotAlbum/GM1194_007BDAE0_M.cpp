#include "cGZWinListBox.h"
#include "cIGZBuffer.h"
#include "cIGZWin.h"
#include "cSC4WinSnapshotAlbum.h"
#include "cSLBuffer.h"
#include "cWinBMPView.h"

#pragma code_seg(".text$007BDAE0")
bool cSC4WinSnapshotAlbum::DoWinMsg(cIGZWin *window, uint32_t messageID, uint32_t data1, uint32_t data2, uint32_t data3)
{
	switch (messageID)
	{
	case 0x9127484a:   // the picture got its other size, cWinBMPViewGVExtra::SetSizeInOut()
		if (picture)
		{
			if (picture->shouldFitImageAtSizeIn)
				SetCurrentFile(currentFile, false);
			if (!data2 && !field_0x18)
			{
				cSLBuffer buffer(0x856ddbac, 0x46a006b0, 0x2558a4cc, 1, false);
				field_0x18 = buffer.mBuffer;
				if (field_0x18)
					field_0x18->AddRef();
			}
			picture->PullToFront();
		}
		return true;
	case 5:   // a key is pressed
		switch (data1)
		{
		case 0x0d:
		case 0x73:
			if (!(data2 & 4))
				break;
		case 0x1b:
			end_dialog(window, 0x42b7c353);
			return true;
		}
		break;
	case 3:
		if (data1 != 0x08710e0f)
		{
			if (data1 == 0x287259f6)
				return on_button_activated(window, data2);
		}
		else
		{
			if (albumList && data2 == albumList->AsIGZWin()->GetID())
			{
				GoToAlbum(albumList->GetSelection());
				return true;
			}
		}
		break;
	case 0xa2bf8ad1:
		return on_shutdown(window);
	case 0xa2bf8ad3:
		return true;
	case 0xa2bf8ad2:   // asks for the smallest and the largest size
		if (window && data1)
		{
			int32_t *sizes = reinterpret_cast<int32_t *>(data1);
			sizes[0] = 100;
			sizes[2] = 1000;
			sizes[1] = 100;
			sizes[3] = 1000;
			return true;
		}
		break;
	}
	return false;
}
#pragma code_seg()
