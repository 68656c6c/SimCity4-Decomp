#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "cISC4ViewInputControl.h"
#include "cISCResExemplar.h"
#include "cRZString.h"
#include "cSC4View3DWin.h"

bool GetPropertyValue_007E9DB0(const cISCPropertyHolder *properties, uint32_t id, uint32_t &value);   // 0x005FD480
bool GetPropertyValue_007E9DB0(const cISCPropertyHolder *properties, uint32_t id, cIGZString &value);   // 0x005FD570
class cSC4ViewInputControlEffectDisaster_007E9DB0 : public cISC4ViewInputControl
{
public:
	virtual bool Init();
	virtual bool Shutdown();
	virtual uint32_t GetID();
	virtual void SetID(uint32_t id);
	virtual cIGZCursor *GetCursor();
	virtual void SetCursor(uint32_t cursorID);
	virtual void SetCursor(cIGZCursor *pIGZCursor);
	virtual void SetWindow(cIGZWin *pWin);
	virtual bool IsSelfScrollingView();
	virtual bool ShouldStack();
	virtual bool OnCharacter(char value);
	virtual bool OnKeyDown(int32_t vkCode, uint32_t modifiers);
	virtual bool OnKeyUp(int32_t vkCode, uint32_t modifiers);
	virtual bool OnMouseDownL(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseDownR(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseUpL(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseUpR(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseMove(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseWheel(int32_t x, int32_t z, uint32_t modifiers, int32_t wheelDelta);
	virtual bool OnMouseExit();
	virtual void Activate();
	virtual void Deactivate();
	virtual bool AmCapturing();
	cSC4ViewInputControlEffectDisaster_007E9DB0(cISCResExemplar *exemplar);   // 0x00580220
	void SetEffectName(const char *name);   // 0x004BB590
	void SetEffectGroupID(uint32_t id);   // 0x004BB160
	void SetDisasterManager(uint32_t id);   // 0x00580460
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[0xb0];
};
class cSC4ViewInputControlTorch_007E9DB0 : public cISC4ViewInputControl
{
public:
	virtual bool Init();
	virtual bool Shutdown();
	virtual uint32_t GetID();
	virtual void SetID(uint32_t id);
	virtual cIGZCursor *GetCursor();
	virtual void SetCursor(uint32_t cursorID);
	virtual void SetCursor(cIGZCursor *pIGZCursor);
	virtual void SetWindow(cIGZWin *pWin);
	virtual bool IsSelfScrollingView();
	virtual bool ShouldStack();
	virtual bool OnCharacter(char value);
	virtual bool OnKeyDown(int32_t vkCode, uint32_t modifiers);
	virtual bool OnKeyUp(int32_t vkCode, uint32_t modifiers);
	virtual bool OnMouseDownL(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseDownR(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseUpL(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseUpR(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseMove(int32_t x, int32_t z, uint32_t modifiers);
	virtual bool OnMouseWheel(int32_t x, int32_t z, uint32_t modifiers, int32_t wheelDelta);
	virtual bool OnMouseExit();
	virtual void Activate();
	virtual void Deactivate();
	virtual bool AmCapturing();
	cSC4ViewInputControlTorch_007E9DB0();   // 0x005805C0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[0x7c];
};
extern cIGZPersistResourceManager *gResourceManager_007E9DB0;   // 0x00B43CA8

#pragma code_seg(".text$007E9DB0")
void cSC4View3DWin::InvokeDisaster(uint32_t disasterID)
{
    if (disasterID != 0xa9de8784) {
        cGZPersistResourceKey key(0x6534284a, 0x29b6c670, disasterID);
        cRZAutoRefCount<cISCResExemplar> exemplar;
        if (gResourceManager_007E9DB0->GetResource(key, 0xa52160f5, exemplar.AsPPVoid(), 0, 0)) {
            const cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
            uint32_t effectGroup;
            uint32_t disasterManager = 0;
            cRZString effectName;
            GetPropertyValue_007E9DB0(properties, 0x4a08c701, disasterManager);
            if (GetPropertyValue_007E9DB0(properties, 0x4a08c700, effectName)) {
                cRZAutoRefCount<cSC4ViewInputControlEffectDisaster_007E9DB0> control(new cSC4ViewInputControlEffectDisaster_007E9DB0(exemplar));
                SetCurrentViewInputControl(control, 2);
                control->SetEffectName(effectName.c_str());
                if (disasterManager)
                    control->SetDisasterManager(disasterManager);
            } else if (GetPropertyValue_007E9DB0(properties, 0x4a08c702, effectGroup)) {
                cRZAutoRefCount<cSC4ViewInputControlEffectDisaster_007E9DB0> control(new cSC4ViewInputControlEffectDisaster_007E9DB0(exemplar));
                SetCurrentViewInputControl(control, 2);
                control->SetEffectGroupID(effectGroup);
                if (disasterManager)
                    control->SetDisasterManager(disasterManager);
            }
        }
    } else {
        cSC4ViewInputControlTorch_007E9DB0 *torch = new cSC4ViewInputControlTorch_007E9DB0;
        torch->AddRef();
        SetCurrentViewInputControl(torch, 2);
        torch->Release();
    }
}
#pragma code_seg()
