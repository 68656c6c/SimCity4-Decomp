#ifndef SC4_CIGZWINCTRLMGR_H
#define SC4_CIGZWINCTRLMGR_H
// cIGZWinCtrlMgr: makes the standard controls and holds their fonts, bitmaps, sounds and colours ("cIGZDrawService",
// "cIGZFontService", "cIGZBtnService" ... in the private copies). Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll).
// An overload group is written in reverse, see cIGZBuffer.h.
#include "gzcom.h"
#include "cRZRect.h"

class cIGZBuffer;
class cIGZCtrlCreator;
class cIGZFont;
class cIGZString;
class cIGZWinBMP;
class cIGZWinBtn;
class cIGZWinLineInput;
class cIGZWinOptGrp;
class cIGZWinScrollbar;
class cIGZWinSlider;
class cIGZWinSpinner;
class cIGZWinText;

class cIGZWinCtrlMgr : public cIGZUnknown
{
public:
	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cIGZFont *SystemFont(int32_t) = 0;
	virtual void SetSystemFont(int32_t, cIGZFont *) = 0;
	virtual cIGZBuffer *SystemBMP(int32_t) = 0;
	virtual void SetSystemBMP(int32_t, cIGZBuffer *) = 0;
	virtual cIGZWinBtn *CreateButton(uint32_t, uint32_t, const cIGZString &, cIGZBuffer *, const cRZRect *, uint32_t) = 0;   // slot 10
	virtual cIGZWinBtn *CreateButton(uint32_t, const cIGZString &, cIGZBuffer *, const cRZRect *, uint32_t) = 0;   // slot 9
	virtual cIGZWinBtn *CreateToggleButton(uint32_t, const cIGZString &, cIGZBuffer *, const cRZRect *, uint32_t) = 0;
	virtual cIGZWinBtn *CreateRadioCheck(uint32_t, const cIGZString &, cIGZBuffer *, const cRZRect *, uint32_t) = 0;
	virtual cIGZWinText *CreateLabel(uint32_t, const cIGZString &) = 0;
	virtual cIGZWinOptGrp *CreateOptGrp(uint32_t, const cIGZString &, const cRZRect *) = 0;
	virtual cIGZWinBMP *CreateWinBMP(uint32_t, cIGZBuffer *, bool) = 0;
	virtual cIGZWinSlider *CreateSlider(uint32_t, int32_t, int32_t, int32_t, int32_t) = 0;
	virtual cIGZWinScrollbar *CreateScrollbar(uint32_t, int32_t, int32_t, int32_t, int32_t) = 0;
	virtual cIGZWinSpinner *CreateSpinner(uint32_t, int32_t, int32_t, int32_t, int32_t, int32_t) = 0;
	virtual cIGZWinLineInput *CreateLineInput(uint32_t, bool) = 0;
	virtual cIGZWinBtn *CreateFixedButton(uint32_t, const cIGZString &, cIGZBuffer *, const cRZRect *, uint32_t) = 0;   // slot 20
	virtual cIGZWinBtn *CreateFixedToggleButton(uint32_t, const cIGZString &, cIGZBuffer *, const cRZRect *, uint32_t) = 0;
	virtual cIGZWinBtn *CreateCheckBox(uint32_t, const cIGZString &, cIGZBuffer *, const cRZRect *, uint32_t) = 0;
	virtual cIGZWinBtn *CreateRadioButton(uint32_t, const cIGZString &, cIGZBuffer *, const cRZRect *, uint32_t) = 0;
	virtual bool RegisterCtrlCreator(cIGZCtrlCreator *) = 0;
	virtual bool RemoveCtrlCreator(cIGZCtrlCreator *) = 0;
	virtual bool CreateCtrl(uint32_t, uint32_t, void **) = 0;
	virtual void SetSystemSndVol(int32_t) = 0;
	virtual int32_t GetSystemSndVol() = 0;
	virtual uint32_t SystemSndID(int32_t) = 0;
	virtual void SetSystemSndID(int32_t, uint32_t) = 0;   // slot 30
	virtual uint32_t DefaultColor(int32_t) = 0;   // slot 32
	virtual void DefaultColor(int32_t, uint8_t &, uint8_t &, uint8_t &) = 0;   // slot 31
	virtual void SetDefaultColor(int32_t, uint32_t) = 0;   // slot 34
	virtual void SetDefaultColor(int32_t, uint8_t, uint8_t, uint8_t) = 0;   // slot 33
	virtual cIGZString *DefaultText(int32_t) = 0;
	virtual void SetDefaultText(int32_t, cIGZString *) = 0;
	virtual cIGZString *GetFontMapping(int32_t) = 0;
	virtual int32_t GetFontMappingID(cIGZString *) = 0;
	virtual void SetFontMapping(int32_t, cIGZString *) = 0;
	virtual uint32_t GetDoubleClickTimeMilliseconds() = 0;   // slot 40
	virtual void SetDoubleClickTimeMilliseconds(uint32_t) = 0;
	virtual bool CreateDefaultCtrl(uint32_t, uint32_t, void **) = 0;
};

cIGZWinCtrlMgr *RZGetWinCtrlMgr();   // 0x00913C72, our name

#endif
