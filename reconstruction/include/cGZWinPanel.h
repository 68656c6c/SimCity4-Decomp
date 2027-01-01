#ifndef SC4_CGZWINPANEL_H
#define SC4_CGZWINPANEL_H

#include "cGZWin.h"
#include "cIGZWinPanel.h"
#include "cRZRect.h"

class cIGZBuffer;
class cIGZFont;
class cIGZObjA;

typedef void (*PanelCallback)(uint32_t command, uint32_t data, void *context);

class cGZWinPanel : public cGZWin, public cIGZWinPanel
{
public:
	cGZWinPanel(uint32_t style);
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool Init();
	virtual bool Shutdown();
	virtual bool GZPaint();
	virtual bool GZOnMouseDownL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseUpL(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnMouseMove(int32_t x, int32_t z, uint32_t flags);
	virtual bool GZOnCommand(uint32_t command, uint32_t data);
	virtual ~cGZWinPanel();
	virtual bool SetBackground(cIGZBuffer *bmp);
	virtual cIGZWin *AddListBox(const cRZRect *area);
	virtual cIGZWin *AddBMP(const cRZRect *area, cIGZBuffer *buffer);
	virtual cIGZWin *AddBtn(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddCombo(const cRZRect *area, uint32_t a);
	virtual cIGZWin *AddLineInput(const cRZRect *area);
	virtual cIGZWin *AddSlider(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction);
	virtual cIGZWin *Scrollbar(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value, int32_t direction);
	virtual cIGZWin *AddSpinner(const cRZRect *area, int32_t minValue, int32_t maxValue, int32_t value);
	virtual cIGZWin *AddText(const cRZRect *area, cIGZString const &caption, uint32_t alignment, bool transparent);
	virtual cIGZWin *AddTextEdit(const cRZRect *area, cIGZObjA *obj);
	virtual cIGZWin *AddCheck(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddOptionGroup(const cRZRect *area, cIGZString const &caption);
	virtual cIGZWin *AddLineGraph(const cRZRect *area);
	virtual cIGZWin *AddBarGraph(const cRZRect *area);
	virtual cIGZWin *AddScatterGraph(const cRZRect *area);
	virtual cRZRect GetRect();
	void BeginDrag(int32_t x, int32_t z);   // 0x0099BDA4
	virtual uint32_t GetStyle();
	virtual void SetCallback(PanelCallback callback, void *context);

protected:
	cIGZFont *font1;       // +0xDC
	cIGZFont *font2;       // +0xE0
	bool flagE4;
	cIGZBuffer *bmp;       // +0xE8
	bool flagEC;
	cRZRect rect;          // +0xF0
	PanelCallback callback;   // +0x100
	void *context;         // +0x104
	uint32_t style;        // +0x108
};

#endif
