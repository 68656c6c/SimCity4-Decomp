#include <string>
#include <string.h>
#include "cIGZPersistDBSegment.h"
#include "cIGZPersistDBSegmentDirectoryFiles.h"
#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$00483B20")
bool cSC4WinLotConfigurationEditor::CreateNewLotConfiguration()
{
	identity.lotConfigurationID = 0;
	identity.key = cGZPersistResourceKey(0, 0, 0);
	identity.path.erase();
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
	lotConfiguration = new cSC4LotConfiguration;
	lotConfiguration->id = 0;
	lotConfiguration->name = "New Lot";
	lotConfiguration->width = 1;
	lotConfiguration->depth = 1;
	lotConfiguration->maximumSlopeBeforeFoundation = 5.0f;
	lotConfiguration->maximumSlope = 90.0f;
	lotConfiguration->minimumSlope = 0.0f;
	lotConfiguration->compatibleWithWater = false;
	dataHasChanged = false;
	SetTitle();
	return true;
}
#pragma code_seg()
