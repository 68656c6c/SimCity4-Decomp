#include <vector>
#include "cIGZBuffer.h"
#include "cIGZFont.h"
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSegmentDirectoryFiles.h"
#include "cIGZWinBMP.h"
#include "cIGZWinText.h"
#include "cISC4LotConfigurationManager.h"
#include "cISC4NetworkTool.h"
#include "cSC4WinLotConfigurationEditor.h"

class cSC4WinLotConfigurationChooser : public cIGZUnknown   // TODO(layout): the window with the list of lots; only its reference count is used here
{
public:
	void DoLotConfigurationEditorClosed(cSC4WinLotConfigurationEditor *editor);   // 0x0047C4B0
};

#pragma code_seg(".text$0047C510")
bool cSC4WinLotConfigurationEditor::Shutdown()
{
	if (IsInitialized())
	{
		if (cSC4WinLotConfigurationChooser *owner = chooser)
			owner->DoLotConfigurationEditorClosed(this);
		if (font)
		{
			font->Release();
			font = 0;
		}
		field_0x134 = 0;
		lotImage = 0;
		statusText = 0;
		chooser = 0;
		lotConfigurationManager = 0;
		if (identity.segment)
		{
			identity.segment->Release();
			identity.segment = 0;
		}
		if (identity.directory)
		{
			identity.directory->Release();
			identity.directory = 0;
		}
		if (streetTool)
		{
			streetTool->Shutdown();
			streetTool->Release();
			streetTool = 0;
		}
		if (roadTool)
		{
			roadTool->Shutdown();
			roadTool->Release();
			roadTool = 0;
		}
		if (!baseTextureBuffers.empty())
		{
			for (std::vector<cIGZBuffer *>::iterator it = baseTextureBuffers.begin(), end = baseTextureBuffers.end(); it != end; ++it)
			{
				if (*it)
					(*it)->Release();
			}
		}
	}
	return cGZWinGen::Shutdown();
}
#pragma code_seg()
