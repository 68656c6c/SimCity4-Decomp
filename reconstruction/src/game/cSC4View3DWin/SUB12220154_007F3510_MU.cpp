// cSC4View3DWin::ProcessCheatCode (007F3510)
// The order of the case blocks decides which of the equal tails are merged; the order between the
// blocks that do not take part in that is not known.
#include "cRZString.h"
#include "cRZAutoRefCount.h"
#include "cISC4ViewInputControl.h"
#include "cIGZCmdLine.h"
#include "cISC4OccupantFilter.h"
#include "cRZCmdLine.h"
#include "cSC4CameraControl.h"
#include "cSC4View3DWin.h"

double RZAtofA_007F3510(const char *text);   // 0x0090FC5B

class cSC4ViewInputControlTollBooth_007F3510 : public cISC4ViewInputControl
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
	cSC4ViewInputControlTollBooth_007F3510();                           // 0x004D9E80
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[0x34];
};
class cSC4ViewInputControlGameOfLife_007F3510 : public cISC4ViewInputControl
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
	cSC4ViewInputControlGameOfLife_007F3510();                           // 0x004BC310
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[0x84];
};
class cSC4ViewInputControlPlaceLot_007F3510 : public cISC4ViewInputControl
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
	cSC4ViewInputControlPlaceLot_007F3510(int mode, uint32_t, uint32_t, bool);   // 0x004C0430
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	char pad_0x04[0x154];
};

// The interface 0xE4FDA3D4 of the view filters; slot 5 tells which one it is.
class cViewFilterInterface_007F3510 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c();
	virtual void vfn_0x10();
	virtual uint32_t GetType();                        // +0x14
};
class cFilterInterface0x4_007F3510
{
public:
	virtual void vfn_b_0x00_007F3510();
};
class cSC4OccupantFilter_007F3510 : public cISC4OccupantFilter, public cFilterInterface0x4_007F3510
{
public:
	cSC4OccupantFilter_007F3510();                              // 0x005EA080
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool IsOccupantIncluded(cISC4Occupant *pOccupant);
	virtual bool IsOccupantTypeIncluded(uint32_t dwType);
	virtual bool IsPropertyHolderIncluded(cISCPropertyHolder *pProperties);

	int field_0x08;
};
class cViewOccupantFilter_007F3510 : public cSC4OccupantFilter_007F3510   // vtables 0x00A88084, 0x00A8806C
{
public:
	cViewOccupantFilter_007F3510() : field_0x0c(false), field_0x0d(false), field_0x0e(false) {}
	virtual bool IsPropertyHolderIncluded(cISCPropertyHolder *pProperties);
	virtual void vfn_b_0x00_007F3510();
	bool field_0x0c, field_0x0d, field_0x0e;
};
class cSC4RealisticOccupantFilter_007F3510 : public cViewOccupantFilter_007F3510
{
public:
	cSC4RealisticOccupantFilter_007F3510();                     // 0x004666C0
};

#pragma code_seg(".text$007F3510")
bool cSC4View3DWin::ProcessCheatCode(uint32_t cheat, cRZCmdLine &arguments)
{
	const cIGZCmdLine &argumentsList = reinterpret_cast<const cIGZCmdLine &>(arguments);
	switch (cheat)
	{
	case 0x88f3d4bb:
	case 0x88f3d4bc:
		if (static_cast<int>(argumentsList.argc()) >= 3)
		{
			SetRenderProperties(arguments.GetArgument(1), arguments.GetArgument(2));
			return true;
		}
		if (static_cast<int>(argumentsList.argc()) >= 2)
		{
			SetRenderProperties(arguments.GetArgument(1), cRZString());
			return true;
		}
		SetErrorReportString("Cheat code usage: renderprop <property name> [0|1] [true|false]");
		return false;
	case 0x8ab730ae:
		terrainQueryEnabled = true;
		if (static_cast<int>(argumentsList.argc()) > 1)
		{
			cRZString value(arguments.GetArgument(1));
			value.MakeLower();
			if (value == "off")
				terrainQueryEnabled = false;
		}
		return true;
	case 0xca7bc5b5:
		if (static_cast<int>(argumentsList.argc()) >= 2)
		{
			float zoom = (float)RZAtofA_007F3510(arguments.GetArgument(1).c_str());
			if (zoom < 0.9f)
				zoom = 0.9f;
			else if (zoom > 64.0f)
				zoom = 64.0f;
			cameraControl->SetCustomMagnification(zoom);
			return true;
		}
		break;
	case 0x6a7a276e:
	{
		cSC4ViewFilterInformation info;
		info.filter = viewFilter;
		cRZAutoRefCount<cViewOccupantFilter_007F3510> filter(new cViewOccupantFilter_007F3510);
		cRZAutoRefCount<cViewFilterInterface_007F3510> filterInterface;
		if (info.filter->QueryInterface(0xe4fda3d4, (void **)&filterInterface.p) && filterInterface->GetType() == 0x8a7a1c2c)
		{
			cViewOccupantFilter_007F3510 *old = static_cast<cViewOccupantFilter_007F3510 *>(info.filter);
			filter->field_0x0d = old->field_0x0d;
			filter->field_0x0c = !old->field_0x0c;
		}
		info.filter = filter;
		SetCurrentViewFilterInfo(info);
		break;
	}
	case 0xaa7a2746:
	{
		cSC4ViewFilterInformation info;
		info.filter = viewFilter;
		cRZAutoRefCount<cViewOccupantFilter_007F3510> filter(new cSC4RealisticOccupantFilter_007F3510);
		cRZAutoRefCount<cViewFilterInterface_007F3510> filterInterface;
		if (info.filter->QueryInterface(0xe4fda3d4, (void **)&filterInterface.p) && filterInterface->GetType() == 0x8a7a1c2c)
		{
			cViewOccupantFilter_007F3510 *old = static_cast<cViewOccupantFilter_007F3510 *>(info.filter);
			filter->field_0x0d = !old->field_0x0d;
			filter->field_0x0e = old->field_0x0e;
			filter->field_0x0c = old->field_0x0c;
		}
		info.filter = filter;
		SetCurrentViewFilterInfo(info);
		break;
	}
	case 0x8973a69c:
	{
		cRZAutoRefCount<cISC4ViewInputControl> control(new cSC4ViewInputControlGameOfLife_007F3510);
		SetCurrentViewInputControl(control, 2);
		return true;
	}
	case 0x4ac096c6:
	{
		cRZAutoRefCount<cISC4ViewInputControl> control(new cSC4ViewInputControlPlaceLot_007F3510(0, 0, 0, false));
		SetCurrentViewInputControl(control, 2);
		return true;
	}
	case 0x4ac096ca:
	{
		cRZAutoRefCount<cISC4ViewInputControl> control(new cSC4ViewInputControlPlaceLot_007F3510(1, 0, 0, false));
		SetCurrentViewInputControl(control, 2);
		return true;
	}
	case 0x0bfd8064:
	{
		cRZAutoRefCount<cISC4ViewInputControl> control(new cSC4ViewInputControlTollBooth_007F3510);
		SetCurrentViewInputControl(control, 2);
		return true;
	}
	case 0x6976afa0:
		AddWinAnimationRecorder(true);
		return true;
	case 0x4a82253e:
		flag_0x446 = true;
		return true;
	case 0x4a972f37:
		flag_0x124 = true;
		return true;
	}
	return false;
}
#pragma code_seg()
