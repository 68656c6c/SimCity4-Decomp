#include "cIGZMessageServer2.h"
#include "cISC43DRender.h"
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISC4ZoneManager.h"
#include "cSTESurfaceWater.h"
#include "cSTETerrain.h"
#include "cSTETerrainView3D.h"
#include "SC4MessageIDs.h"

class cISTEOverlayManager : public cIGZUnknown {};       // without its own functions, they are not needed here
class cSTEOverlayManager : public cISTEOverlayManager, public cISC4ViewObject3D
{
public:
    virtual bool QueryInterface(uint32_t riid, void **ppvObj);
    virtual uint32_t AddRef();
    virtual uint32_t Release();
    virtual bool Update(SC4DrawContext *context);
    virtual bool Pick(const cS3DVector3 &origin, const cS3DVector3 &direction, SC4DrawContext *context, float *hit);
    void Shutdown();   // 0x0073AC90
};
class cSTEWaterWave : public cISC4ViewObject3D { public: bool Shutdown(); };   // 0x00762300
class cSTEWaterRipple : public cISC4ViewObject3D { public: bool Shutdown(); };   // 0x0075FBB0
class cSTESelectedTerrainArea : public cISC4ViewObject3D { public: bool Shutdown(); };   // 0x007505C0
class cS3DTextureBinding
{
public:
    uint32_t AddRef() { return ++refCount; }   // 0x004664A0
    uint32_t Release();   // 0x008090E0
    char pad_0x00[0xc];
    uint32_t refCount;   // +0x0c
};
struct cPreferences_007560F0 { char pad_0x00; bool isGridShown; };
extern cISC43DRender *DAT_00b43dd0;
extern cIGZMessageServer2 *DAT_00b43ccc;
extern cPreferences_007560F0 *DAT_00b43cd8;
extern char DAT_00b4c741;                           // shows the grid
#pragma code_seg(".text$007560F0")
void cSTETerrainView3D::Shutdown()
{
    if (isInitialized) {
        isInitialized = false;
        cISC43DRender *render = DAT_00b43dd0;
        if (render) {
            render->RemoveViewObject(overlayManagers[0]);
            render->RemoveViewObject(overlayManagers[1]);
            render->RemoveViewObject(overlayManagers[2]);
            render->RemoveViewObject(overlayManagers[3]);
            if (cSTEWaterWave *wave = waterWave) render->RemoveViewObject(wave);
            if (cSTEWaterRipple *ripple = waterRipple) render->RemoveViewObject(ripple);
            cSTESelectedTerrainArea *area = selectedArea;
            render->RemoveViewObject(area);
            render->RemoveViewObject(this);
        }
        cIGZMessageServer2 *messageServer = DAT_00b43ccc;
        if (messageServer) {
            messageServer->RemoveNotification(this, kSC4MessageWaterHeightsChanged);
            messageServer->RemoveNotification(this, kSC4MessageTerrainHeightsChanged);
            messageServer->RemoveNotification(this, kSC4MessageToggleTerrainGridDisplay);
            messageServer->RemoveNotification(this, kSC4MessageViewZRChange2);
            messageServer->RemoveNotification(this, kSC4MessageViewTChange2);
            messageServer->RemoveNotification(this, 0xc9da96ea);
        }
        if (cSTEOverlayManager *firstManager = overlayManagers[0]) {
            firstManager->Shutdown();
            overlayManagers[1]->Shutdown();
            overlayManagers[2]->Shutdown();
            overlayManagers[3]->Shutdown();
            overlayManagers[0] = 0;
            overlayManagers[1] = 0;
            overlayManagers[2] = 0;
            overlayManagers[3] = 0;
        }
        if (waterWave) { waterWave->Shutdown(); waterWave->Release(); waterWave = 0; }
        if (waterRipple) { waterRipple->Shutdown(); waterRipple->Release(); waterRipple = 0; }
        if (selectedArea) { selectedArea->Shutdown(); selectedArea->Release(); selectedArea = 0; }
        if (zoneManager) { zoneManager->Release(); zoneManager = 0; }
        if (lotManager) { lotManager->Release(); lotManager = 0; }
        if (surfaceWater) { surfaceWater->Release(); surfaceWater = 0; }
        if (terrain) { terrain->Release(); terrain = 0; }
        if (city) { city->Release(); city = 0; }
        if (DAT_00b43cd8) DAT_00b43cd8->isGridShown = DAT_00b4c741 != 0;
        cRZAutoRefCount<cS3DTextureBinding> &texture = gridTexture;
        texture = 0;
    }
}
#pragma code_seg()
