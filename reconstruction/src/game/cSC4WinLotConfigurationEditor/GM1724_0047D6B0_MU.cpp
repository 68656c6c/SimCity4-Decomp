#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

#pragma code_seg(".text$0047D6B0")
bool cSC4WinLotConfigurationEditor::VerifyObjectsAreWithinLotBounds(bool wholeObject, bool showMessage)
{
	bool result = true;
	cSC4LotConfiguration *lot = lotConfiguration;
	std::vector<cSC4LotConfigurationObject>::iterator it = lot->objects.begin();
	std::vector<cSC4LotConfigurationObject>::iterator end = lot->objects.end();
	for (; it != end; ++it)
	{
		if (it->type == 0 || it->type == 4 || it->type == 1)
		{
			if (!IsObjectWithinLotBounds(it, wholeObject))
			{
				if (showMessage)
				{
					uint32_t answer;
					{
						cRZString message("One or more lot objects don't fit within the lot bounds. Do you want to continue or cancel?");
						answer = MessageBoxA(message, 1);
					}
					if (answer == 0x5301814a)
						break;
				}
				result = false;
				break;
			}
		}
	}
	return result;
}
#pragma code_seg()
