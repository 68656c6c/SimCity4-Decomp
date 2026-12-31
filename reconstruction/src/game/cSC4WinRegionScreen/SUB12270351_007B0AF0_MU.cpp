#include "cRZAutoRefCount.h"
#include "cIGZMessage2Standard.h"
#include "cISC4App.h"
#include "cGZWin.h"
class cIGZMessageTarget2_007B0AF0
{
public:
    virtual bool QueryInterface(uint32_t riid, void **object);    // +0x0
    virtual uint32_t AddRef();    // +0x4
    virtual uint32_t Release();    // +0x8
    virtual bool DoMessage(cIGZMessage2Standard *message);    // +0xc
};
struct SC4Preferences
{
    char pad_0x000[0xf11];
    unsigned char showClouds;   // +0xf11, name inferred
};
extern cISC4App *gApp_007B0AF0;   // 0xB43C94
class cSC4CameraControl_007B0AF0
{
public:
    void SendViewChangeMessage();   // 0x7CC5B0
};
class cSC4WinRegionView_007B0AF0 : public cGZWin
{
};
class cSC4WinRegionClouds_007B0AF0 : public cGZWin
{
};
class cISC4CommandTarget_007B0AF0
{
public:
    virtual void vfn_0x0_007B0AF0();
};
class cSC4WinRegionScreen_007B0AF0 : public cGZWin, public cISC4CommandTarget_007B0AF0, public cIGZMessageTarget2_007B0AF0
{
public:
    virtual bool DoMessage(cIGZMessage2Standard *message);
    bool ProcessCommand_007B0AF0(unsigned int command, void *arguments, void *result);   // 0x7AF720

    cRZAutoRefCount<cSC4WinRegionView_007B0AF0> mRegionView;   // +0xe0
    cRZAutoRefCount<cSC4WinRegionClouds_007B0AF0> mClouds;     // +0xe4
    cRZAutoRefCount<cGZWin> mBackdrop;                // +0xe8
    char pad_0xec[0x164 - 0xec];
    cSC4CameraControl_007B0AF0 *mCameraControl;                // +0x164
};
#pragma code_seg(".text$007B0AF0")
bool cSC4WinRegionScreen_007B0AF0::DoMessage(cIGZMessage2Standard *message)
{
    unsigned int type = message->GetType();
    cRZAutoRefCount<cIGZMessage2Standard> command;
    if (message->QueryInterface(0x4b99446a, command.AsPPVoid()))
    {
        void *arguments = message->GetVoid1();
        void *result = message->GetVoid2();
        ProcessCommand_007B0AF0(type, arguments, result);
        return true;
    }
    switch (type)
    {
    case 0x231bbf91:
    {
        SC4Preferences *preferences = gApp_007B0AF0->GetPreferences();
        if (mClouds)
            mClouds->SetFlag(1, preferences->showClouds != 0);
        break;
    }
    case 0x2b96b3ea:
        mCameraControl->SendViewChangeMessage();
        mBackdrop->SetFlag(1, true);
        break;
    }
    return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
