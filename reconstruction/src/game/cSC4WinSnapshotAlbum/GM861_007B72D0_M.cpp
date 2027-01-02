#include "cIGZBuffer.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinText.h"
#include "cIGZWinTextEdit.h"
#include "cSC4WinSnapshotAlbum.h"
#include "cSLBuffer.h"
#include "cWinBMPView.h"

cIGZWinCtrlMgr *RZGetWinCtrlMgr_00913C72();   // 0x00913C72, RZ::WCM() in the Mac builds

#pragma code_seg(".text$007B72D0")
void cSC4WinSnapshotAlbum::set_to_no_image_file(bool showNoImage)
{
	currentFile.erase();
	if (picture)
	{
		if (showNoImage)
		{
			if (!noImage)
			{
				cSLBuffer buffer(0x856ddbac, 0x46a006b0, 0x2558a4cd, 1, false);
				noImage = buffer.mBuffer;
				if (noImage)
				{
					noImage->AddRef();
					noImage->SetTransparency(RZGetWinCtrlMgr_00913C72()->DefaultColor(0x08963f6c));
				}
			}
			picture->SetBMP(noImage);
		}
		else
			picture->RemoveBMP();
	}
	if (informationText)
		informationText->SetText(cRZString(), false);
	if (descriptionText)
		descriptionText->SetText(cRZString(), false);
	if (imageCountText)
		imageCountText->SetCaption(cRZString());
}
#pragma code_seg()
