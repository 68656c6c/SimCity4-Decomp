// cSC4View3DWin::DoMessage (007F53C0)
#include <list>
#include "cRZAutoRefCount.h"
#include "gzcom.h"
#include "cIGZBuffer.h"
#include "cIGZCommandParameterSet.h"
#include "cIGZMessage2Standard.h"
#include "cIGZWinBtn.h"
#include "cIGZWinMgr.h"
#include "cISC43DRender.h"
#include "cISC4Simulator.h"
#include "cSC4View3DWin.h"
#include "SC4MessageIDs.h"

class cSC4ProgressScreen
{
public:
    void SetCaption(uint32_t id, const cIGZString &text);   // 0x777640
};
struct cRenderOptions_007F53C0 { char pad_0x000[0x39c]; bool flag_0x39C; };
struct cRenderProperties_007F53C0 { char pad_0x000[0xc]; cRenderOptions_007F53C0 *options; };
extern cRenderProperties_007F53C0 *gRenderProperties_007F53C0;   // 0xB43CC4
bool SC4GetPopupModalDialogsSafe();   // 0x5F9000

typedef std::list<cRZAutoRefCount<cIGZMessage2> > tMessageList_007F53C0;
// 0x7E9360: first queued message with the given type
tMessageList_007F53C0::iterator FindMessageOfType_007F53C0(tMessageList_007F53C0::iterator first, tMessageList_007F53C0::iterator last, unsigned type);

#pragma code_seg(".text$007F53C0")
bool cSC4View3DWin::DoMessage(cIGZMessage2 *pMessage)
{
    cIGZMessage2Standard *message = static_cast<cIGZMessage2Standard *>(pMessage);
    unsigned type = message->GetType();
    cRZAutoRefCount<cIGZUnknown> command;
    if (message->QueryInterface(0x4b99446a, (void **)&command.p))
    {
        cIGZCommandParameterSet *input = static_cast<cIGZCommandParameterSet *>(message->GetVoid1());
        cIGZCommandParameterSet *output = static_cast<cIGZCommandParameterSet *>(message->GetVoid2());
        ProcessCommand(type, *input, *output);
        return true;
    }
    switch (type)
    {
        case kSC4MessagePostViewFilterChange:
        if (renderer)
        {
            renderer->ForceFullRedraw();
        }
        break;
        case kSC4MessageFundsChanged:
        case 0x08dac3e7:
        case 0x08dac3e8:
        UpdateBudget();
        break;
        case kSC4MessageCityNameChanged:
        UpdateCityName();
        break;
        case kSC4MessageSave:
        DoSave(static_cast<cIGZPersistDBSegment *>(message->GetVoid1()));
        break;
        case kSC4MessagePreSave:
        RemoveAllViewInputControls(false);
        break;
        case kSC4MessageLoad:
        DoLoad(static_cast<cIGZPersistDBSegment *>(message->GetVoid1()));
        break;
        case kSC4MessagePreCityInit:
        DoPreCityInit();
        break;
        case kSC4MessageCityEstablished:
        DoCityEstablished();
        break;
        case kSC4MessagePreCityShutdown:
        DoPreCityShutdown();
        break;
        case kSC4MessagePostCityInit:
        DoPostCityInit();
        break;
        case kSC4MessageCityObliterated:
        DoCityObliterated();
        break;
        case 0x44778233:
        UpdateAmbientLightLevel();
        break;
        case 0x44778231:
        {
            uint32_t time = message->GetData2();
            Update24HourClock(time, message->GetData3());
            break;
        }
        case kSC4MessageProgressMessage:
        {
            cRZAutoRefCount<cIGZString> text;
            if (message->GetString(0x089b7dc8, (void **)&text.p))
            {
                cIGZString *caption = text;
                uint32_t id = message->GetData1();
                cSC4ProgressScreen *screen = progressScreen;
                if (screen)
                {
                    screen->SetCaption(id, *caption);
                }
            }
            break;
        }
        case kSC4MessageSimNewDay:
        UpdateSimulationClock();
        UpdatePopulation();
        break;
        case kSC4MessageSimSpeedChange:
        UpdateSpeedButtons();
        break;
        case kSC4MessageSimNewMonth:
        UpdateMayorRatingBar();
        break;
        case kSC4MessageViewZRChange3:
        case kSC4MessageViewTChange3:
        if (!gRenderProperties_007F53C0->options->flag_0x39C)
        {
            if (type == kSC4MessageViewZRChange3)
            {
                UpdateZoomButtons();
                AddBackgroundImageToRenderer();
            }
            DoTemporarySimHiddenPause();
            if (flag_0x118)
            {
                int x, y;
                winMgr->GetCursorScreenPosition(x, y);
                GZOnMouseMove(x, y, mouseModifiers);
            }
        }
        break;
        case kSC4MessagePostViewRefresh:
        DoTemporarySimHiddenPause();
        break;
        case kSC4MessageSimHiddenPauseChange:
        case kSC4MessageSimPauseChange:
        case kSC4MessageCitySituationActivationChange:
        if (simulator)
        {
            cRZAutoRefCount<cIGZWinBtn> pauseButton;
            if (mainWindow->GetChildAs(0xc998bb81, 0x8810, pauseButton.AsPPVoid()))
            {
                pauseButton->SetBtnFlag(1, simulator->IsPaused());
                pauseButton->Flash(simulator->IsPaused() ? -16 : 0, 1000);
            }
        }
        UpdateSpeedButtons();
        UpdateAlertBorder();
        if (type == kSC4MessageCitySituationActivationChange)
        {
            uint32_t progress = message->GetData1();
            UpdateMissionProgress(message->GetIGZUnknown(), progress);
        }
        break;
        case kSC4MessageEndGameForBudgetFailure:
        if (!SC4GetPopupModalDialogsSafe())
        {
            if (pendingMessages.end() == FindMessageOfType_007F53C0(pendingMessages.begin(), pendingMessages.end(), message->GetType()))
            {
                cRZAutoRefCount<cIGZMessage2> queued_007F53C0(message);
                pendingMessages.push_back(queued_007F53C0);
            }
        }
        else
        {
            DoBudgetFailure();
        }
        break;
        case 0xca1b1e64:
        if (secondaryMenuID == 0x49923239)
        {
            CloseSecondaryMenu();
        }
        case 0xaa1b2002:
        GetChildWindowFromIDRecursive(0x8991ee08)->SetFlag(2, type == 0xaa1b2002);
        UpdateAlertBorder();
        break;
        case kSC4MessageCitySituationProgressChange:
        UpdateMissionProgress(message->GetIGZUnknown(), 1);
        break;
    }
    return true;
}
#pragma code_seg()
