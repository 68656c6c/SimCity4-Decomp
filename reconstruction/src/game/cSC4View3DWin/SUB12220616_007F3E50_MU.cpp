#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cRZVariant.h"
#include "cGZMessage.h"
#include "cRZCmdLine.h"
#include "cIGZCommandParameterSet.h"
#include "cIGZCommandServer.h"
#include "cIGZWinKeyAccelerator.h"
#include "cSC4View3DWin.h"
#include "SC4MessageIDs.h"
struct sKeyOrButtonEvent_007F3E50 { int field_0x00; int x, y; };           // data3 of message 0x1B
extern cIGZCommandServer *gCommandServer_007F3E50;                       // 0xB43CB0
class cSC4HTMLLinkHandler_007F3E50
{
public:
	bool DoURL(const cIGZString &url, void *);       // 0x78D140
};
extern void *gCity_007F3E50;                                            // 0xB43CEC
namespace nsSC4TutorialSystem { bool FilterUICommandMessage(cGZMessage &message); }   // 0x0043F530
#pragma code_seg(".text$007F3E50")
bool cSC4View3DWin::DoMessage(cGZMessage &message)
{
	nsSC4TutorialSystem::FilterUICommandMessage(message);
	switch (message.type)
	{
	case 3:
		if (message.data1 == 0x287259f6)
			break;
		if (message.data1 == 0x49d993d4)
		{
			SetFocus();
			InvokeCatalogItemCommand(message.data2, message.data3, true);
			return true;
		}
		break;
	case 0x1b:
		if (message.data2 == 5 || message.data2 == 6)
		{
			sKeyOrButtonEvent_007F3E50 *event = reinterpret_cast<sKeyOrButtonEvent_007F3E50 *>(message.data3);
			int key = event->x;
			int modifiers = event->y;
			cGZMessage command = { 0, 0, 0, 0 };
			bool down = message.data2 == 5;
			if (down)
			{
				if (ProcessKeyDown(key, modifiers))
					return true;
			}
			else if (ProcessKeyUp(key, modifiers))
				return true;
			if (viewKeyAccelerator->TestForAccelerator(key, modifiers, down, command))
			{
				cRZAutoRefCount<cIGZCommandParameterSet> parameters;
			cIGZCommandServer *server = gCommandServer_007F3E50;
				server->CreateCommandParameterSet(reinterpret_cast<cIGZCommandParameterSet **>(parameters.AsPPVoid()));
				parameters->AppendParameter(cRZVariant((uint32_t)command.data1));
				parameters->AppendParameter(cRZVariant((uint32_t)command.data2));
				parameters->AppendParameter(cRZVariant((uint32_t)command.data3));
				gCommandServer_007F3E50->ExecuteCommand(command.type, parameters, 0);
				return true;
			}
			return false;
		}
		break;
	case 0xd:
	case 0x13:
	case 0x14:
		if (message.type == 0x13)
		{
			flag_0x118 = true;
			Update24HourClockHover();
			return cGZWin::DoMessage(message);
		}
		if (message.type == 0x14)
			flag_0x118 = false;
		Update24HourClockHover();
		break;
	case 0x10:
		if (gCity_007F3E50)
		{
			keyScrollX = 0;
			keyScrollZ = 0;
			edgeScrollX = 0;
			edgeScrollZ = 0;
			RecalcScrollVelocity();
			ScrollStop();
			GZOnMouseExit(0);
		}
		return true;
	case 0x230e27ac:
	{
		cRZCmdLine arguments(reinterpret_cast<cIGZString *>(message.data2)->ToChar());
		unsigned cheat = message.data1;
		return ProcessCheatCode(cheat, arguments);
	}
	case 0xe4a85d91:
	{
		cIGZString *url = reinterpret_cast<cIGZString *>(message.data2);
		return !cSC4HTMLLinkHandler_007F3E50().DoURL(*url, 0);
	}
	case kSC4MessageAdvisors_DataMapWindow:
	case kSC4MessageAdvisors_GraphWindow:
	case kSC4MessageAdvisors_BudgetWindow:
		HandleAdviceLinkMessage(message);
		break;
	case 0x30:
		break;
	}
	return cGZWin::DoMessage(message);
}
#pragma code_seg()
