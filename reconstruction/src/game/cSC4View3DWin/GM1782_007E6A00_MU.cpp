#include "cISC4ViewInputControl.h"
#include "cSC4View3DWin.h"

class cSC4ViewInputControlCityScroll_007E6A00 : public cISC4ViewInputControl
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
	static void *operator new(size_t size) { return ::operator new(size); }
	cSC4ViewInputControlCityScroll_007E6A00();   // 0x004B7DC0
	void SetMouseScroll(int x, int z);   // 0x004B82F0
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[0x44];
};

#pragma code_seg(".text$007E6A00")
bool cSC4View3DWin::GZOnMouseDownR(int32_t x, int32_t z, uint32_t flags)
{
    mouseModifiers = flags;
    GZSetCapture();
    for (int i = persistentInputControls.size() - 1; i >= 0 && (unsigned)i < persistentInputControls.size(); --i)
    {
        cRZAutoRefCount<cISC4ViewInputControl> control(persistentInputControls[i]);
        if (control->OnMouseDownR(x, z, flags))
            return true;
    }
    for (int j = inputControls.size() - 1; j >= 0 && (unsigned)j < inputControls.size(); --j)
    {
        cRZAutoRefCount<cISC4ViewInputControl> control(inputControls[j]);
        if (control->OnMouseDownR(x, z, flags))
            return true;
    }
    mouseDownX = x;
    mouseDownZ = z;
    mouseMoved = false;
    cSC4ViewInputControlCityScroll_007E6A00 *scroll = new cSC4ViewInputControlCityScroll_007E6A00;
    scroll->AddRef();
    SetCurrentViewInputControl(scroll, 0);
    scroll->SetMouseScroll(x, z);
    scroll->Release();
    return true;
}
#pragma code_seg()
