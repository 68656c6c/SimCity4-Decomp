#include <string>
#include "cRZString.h"
typedef unsigned int uint32_t;

#include <vector>

// Virtual slots without a known role are named after their vtable offset.
#define SLOT(n) virtual void vfn_0x##n();
#define SLOT4_0047F480(n) SLOT(n##0) SLOT(n##4) SLOT(n##8) SLOT(n##c)

struct cSC4LotConfigurationObject_0047F480   // TODO(layout): only the size, the type and the string are known
{
	unsigned char type;                 // 0 is a building
	unsigned char field_0x01, field_0x02, field_0x03;
	int fields_0x04[9];
	std::string name;                   // +0x28
};
struct cSC4LotConfiguration_0047F480
{
	char pad_0x00[0x90];
	std::vector<cSC4LotConfigurationObject_0047F480> objects;    // +0x90
};
class cSC4WinLotConfigurationEditor_0047F480
{
public:
	SLOT4_0047F480(0) SLOT4_0047F480(1) SLOT4_0047F480(2) SLOT4_0047F480(3) SLOT4_0047F480(4) SLOT4_0047F480(5) SLOT4_0047F480(6) SLOT4_0047F480(7) SLOT4_0047F480(8) SLOT4_0047F480(9) SLOT4_0047F480(a) SLOT4_0047F480(b)
	SLOT4_0047F480(c) SLOT4_0047F480(d) SLOT4_0047F480(e) SLOT4_0047F480(f) SLOT4_0047F480(10) SLOT4_0047F480(11) SLOT4_0047F480(12) SLOT4_0047F480(13) SLOT4_0047F480(14) SLOT4_0047F480(15) SLOT4_0047F480(16)
	virtual void vfn_0x170_0047F480();

	void GetLotConfigurationObjectName(const cSC4LotConfigurationObject_0047F480 &object, cRZString &name, bool capitalize);   // 0x0047F480
	uint32_t ShowMessage_0047F480(cRZString &message, int buttons);                                    // 0x0047D610
	void UpdateControls_0047F480();                                                                    // 0x0047E060
	void DeleteLotConfigurationObject(cSC4LotConfigurationObject_0047F480 *object, bool confirm);

	char pad_0x04[0x18c];
	cSC4LotConfiguration_0047F480 *lotConfiguration;             // +0x190
	char pad_0x194[0x1c];
	cSC4LotConfigurationObject_0047F480 *selectedObject;         // +0x1b0
	char pad_0x1b4[0x30];
	int buildingState;                                  // +0x1e4
};
// 0047F480 (also a match of its own): its body has to be visible here: cl
// then knows that the name does not escape and keeps its buffer in a register.
#pragma code_seg(".text$0047F480")
void cSC4WinLotConfigurationEditor_0047F480::GetLotConfigurationObjectName(const cSC4LotConfigurationObject_0047F480 &object, cRZString &name, bool capitalize)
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
void cSC4WinLotConfigurationEditor_0047F480::DeleteLotConfigurationObject(cSC4LotConfigurationObject_0047F480 *object, bool confirm)
{
	if (confirm)
	{
		cRZString name;
		cRZString message;
		GetLotConfigurationObjectName(*object, name, false);
		message.Sprintf("Are you sure you want to delete this %s?", name.c_str());
		if (ShowMessage_0047F480(message, 3) == 0x53018149)
			return;
	}
	if (object->type == 0)
		buildingState = 0;
	std::vector<cSC4LotConfigurationObject_0047F480> &objects = lotConfiguration->objects;
	for (std::vector<cSC4LotConfigurationObject_0047F480>::iterator it = objects.begin(); it != lotConfiguration->objects.end(); ++it)
	{
		if (it == object)
		{
			objects.erase(it);
			break;
		}
	}
	if (selectedObject == object)
		selectedObject = 0;
	UpdateControls_0047F480();
	vfn_0x170_0047F480();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
