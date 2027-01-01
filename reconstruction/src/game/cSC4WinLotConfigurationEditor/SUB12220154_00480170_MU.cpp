#include <string>
#include "cSC4LotConfiguration.h"
#include "cSC4WinLotConfigurationEditor.h"

// 0047F480 (also a match of its own): its body has to be visible here: cl
// then knows that the name does not escape and keeps its buffer in a register.
#pragma code_seg(".text$0047F480")
void cSC4WinLotConfigurationEditor::GetLotConfigurationObjectName(const cSC4LotConfigurationObject &object, cRZString &name, bool capitalize)
{
	switch (object.type)
	{
	case 0:
		{
			cRZString text("building");
			name = text;
		}
		if (capitalize)
			*name.begin() = 'B';
		break;
	case 1:
		{
			cRZString text("prop");
			name = text;
		}
		if (capitalize)
			*name.begin() = 'P';
		break;
	case 2:
		{
			cRZString text("lot texture");
			name = text;
		}
		if (capitalize)
			*name.begin() = 'L';
		break;
	case 3:
		{
			cRZString text("foundation");
			name = text;
		}
		if (capitalize)
			*name.begin() = 'F';
		break;
	case 4:
		{
			cRZString text("flora");
			name = text;
		}
		if (capitalize)
			*name.begin() = 'F';
		break;
	case 7:
		{
			cRZString text("network");
			name = text;
		}
		if (capitalize)
			*name.begin() = 'N';
		break;
	default:
		{
			cRZString text("unknown");
			name = text;
		}
		if (capitalize)
			*name.begin() = 'U';
		break;
	}
}
#pragma code_seg()
#pragma code_seg(".text$00480170")
void cSC4WinLotConfigurationEditor::DeleteLotConfigurationObject(cSC4LotConfigurationObject *object, bool confirm)
{
	if (confirm)
	{
		cRZString name;
		cRZString message;
		GetLotConfigurationObjectName(*object, name, false);
		message.Sprintf("Are you sure you want to delete this %s?", name.c_str());
		if (MessageBoxA(message, 3) == 0x53018149)
			return;
	}
	if (object->type == 0)
		selectedBuildingType = 0;
	std::vector<cSC4LotConfigurationObject> &objects = lotConfiguration->objects;
	for (std::vector<cSC4LotConfigurationObject>::iterator it = objects.begin(); it != lotConfiguration->objects.end(); ++it)
	{
		if (it == object)
		{
			objects.erase(it);
			break;
		}
	}
	if (selectedObject == object)
		selectedObject = 0;
	DrawCurrentLotConfiguration();
	InvalidateSelfAndParents();
}
#pragma code_seg()
