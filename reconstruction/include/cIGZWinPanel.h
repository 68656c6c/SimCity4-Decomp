#ifndef SC4_CIGZWINPANEL_H
#define SC4_CIGZWINPANEL_H

#include "cRZRect.h"
#include "gzcom.h"

class cIGZBuffer;
class cIGZObjA;
class cIGZString;
class cIGZWin;

typedef void (*PanelCallback)(uint32_t command, uint32_t data, void *context);

class cIGZWinPanel : public cIGZUnknown
{
public:
	virtual bool SetBackground(cIGZBuffer *bmp) = 0;   // slot 3
	virtual cIGZWin *AddListBox(const cRZRect *area) = 0;
	virtual cIGZWin *AddBMP(const cRZRect *area, cIGZBuffer *buffer) = 0;
	virtual cIGZWin *AddBtn(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddCombo(const cRZRect *area, uint32_t a) = 0;
	virtual cIGZWin *AddLineInput(const cRZRect *area) = 0;
	virtual cIGZWin *AddSlider(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWin *Scrollbar(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction) = 0;
	virtual cIGZWin *AddSpinner(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value) = 0;
	virtual cIGZWin *AddText(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent) = 0;
	virtual cIGZWin *AddTextEdit(const cRZRect *area, cIGZObjA *obj) = 0;
	virtual cIGZWin *AddCheck(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddOptionGroup(const cRZRect *area, cIGZString const &caption) = 0;
	virtual cIGZWin *AddLineGraph(const cRZRect *area) = 0;
	virtual cIGZWin *AddBarGraph(const cRZRect *area) = 0;
	virtual cIGZWin *AddScatterGraph(const cRZRect *area) = 0;
	virtual cRZRect GetRect() = 0;
	virtual uint32_t GetStyle() = 0;
	virtual void SetCallback(PanelCallback callback, void *context) = 0;
};

#endif
