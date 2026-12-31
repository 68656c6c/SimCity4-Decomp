#ifndef SC4_CIGZFONTSERVICE_H
#define SC4_CIGZFONTSERVICE_H

#include "gzcom.h"

class cIGZBuffer;
class cIGZFont;
class cIGZString;
class cIGZWinBMP;
class cIGZWinBtn;
class cIGZWinLabel;
class cIGZWinLineInput;
class cIGZWinOptGrp;
class cIGZWinScrollbar;
class cIGZWinSlider;
class cIGZWinSpinner;
struct cRZRect;

// the control manager (gzcom's cIGZWinCtrlMgr), under the name of the service getter
class cIGZFontService : public cIGZUnknown
{
public:
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual cIGZFont *SystemFont(int32_t id) = 0;   // slot 5
	virtual void SetSystemFont(int32_t id, cIGZFont *font) = 0;
	virtual cIGZBuffer *SystemBMP(int32_t id) = 0;   // slot 7
	virtual void SetSystemBMP(int32_t id, cIGZBuffer *buffer) = 0;
	virtual cIGZWinBtn *CreateButton5(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;   // 9
	virtual cIGZWinBtn *CreateButton6(uint32_t style, uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinBtn *CreateToggleButton(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinBtn *CreateRadioCheck(uint32_t id, cIGZString const &caption, cIGZBuffer *image, const cRZRect *area, uint32_t key) = 0;
	virtual cIGZWinLabel *CreateLabel(uint32_t id, cIGZString const &caption) = 0;   // 13
	virtual cIGZWinOptGrp *CreateOptGrp(uint32_t id, cIGZString const &caption, const cRZRect *area) = 0;
	virtual cIGZWinBMP *CreateWinBMP(uint32_t id, cIGZBuffer *buffer, bool updateSize) = 0;   // 15
	virtual cIGZWinSlider *CreateSlider(uint32_t id, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWinScrollbar *CreateScrollbar(uint32_t id, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWinSpinner *CreateSpinner(uint32_t id, int32_t type, int32_t minValue, int32_t maxValue, int32_t step, int32_t value) = 0;
	virtual cIGZWinLineInput *CreateLineInput(uint32_t id, bool editable) = 0;   // 19
	virtual void S20() = 0; virtual void S21() = 0; virtual void S22() = 0; virtual void S23() = 0;
	virtual void S24() = 0; virtual void S25() = 0; virtual void S26() = 0; virtual void S27() = 0;
	virtual void S28() = 0; virtual void S29() = 0; virtual void S30() = 0; virtual void S31() = 0;
	virtual uint32_t DefaultColor1(int32_t id) = 0;   // slot 32
};

#endif
