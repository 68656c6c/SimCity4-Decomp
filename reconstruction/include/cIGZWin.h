#ifndef SC4_CIGZWIN_H
#define SC4_CIGZWIN_H
// cIGZWin (IID 0x22BA0121): the interface of every window of the framework, 148 slots.
// Names: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll)
// and the Mac build (work/gx/classtables, ./sc4 names evidence show). Order: the vtable of cGZWin (0x00ADC8D8).
// cl puts all overloads of a name where the first one stands, the last one declared first. So each group is written in
// reverse here and in every class that is a base of its own; "slot" is the place in the vtable.
// Interfaces a window only hands around are declared, not defined: include cIGZWinMgr.h, cIGZDrawContext.h, cIGZBuffer.h ...
#include "gzcom.h"
#include "cGZMessage.h"
#include "cRZColor.h"
#include "cRZRect.h"

class cIGZBuffer;
class cIGZCursor;
class cIGZDrawContext;
class cIGZKeyboard;
class cIGZString;
class cIGZVariant;
class cIGZWin;
class cIGZWinKeyAccelerator;
class cIGZWinMessageFilter;
class cIGZWinMgr;

typedef bool (*EnumChildrenCallback)(cIGZWin *parent, uint32_t id, void *object, void *context);
typedef bool (*SortChildrenCallback)(cIGZWin *a, cIGZWin *b, void *context);
typedef bool (*EnumParamsCallback)(cIGZWin *win, uint32_t key, cIGZVariant *value, void *context);

class cIGZWin : public cIGZUnknown
{
public:
	virtual bool DoMessage(cGZMessage &msg) = 0;   // slot 3
	virtual bool Init() = 0;
	virtual bool Shutdown() = 0;
	virtual cIGZWinMgr *GetWindowManager() = 0;
	virtual bool SetWindowManager(cIGZWinMgr *winMgr) = 0;
	virtual cIGZKeyboard *GetKeyboard() = 0;
	virtual bool SetKeyboard(cIGZKeyboard *keyboard) = 0;
	virtual cIGZWin *GetMainWindow() = 0;   // slot 10
	virtual cIGZWin *GetParentWin() = 0;
	virtual bool SetParentWin(cIGZWin *win) = 0;
	virtual int32_t GetChildCount() = 0;
	virtual bool ChildAdd(cIGZWin *win) = 0;
	virtual bool ChildRemove(cIGZWin *win) = 0;
	virtual bool ChildDelete(cIGZWin *win) = 0;
	virtual bool ChildDeleteAbsolute(cIGZWin *win) = 0;
	virtual bool ChildDeleteAll() = 0;
	virtual bool ChildExists(cIGZWin *win) = 0;   // slot 20
	virtual bool ChildExists(uint32_t id) = 0;   // slot 19
	virtual bool IsWinInParentChain(cIGZWin *win) = 0;
	virtual bool IsWinInChildChain(cIGZWin *win) = 0;
	virtual bool PullToFront() = 0;
	virtual bool SendToBack() = 0;
	virtual bool ChildToFront(cIGZWin *win) = 0;   // slot 26
	virtual bool ChildToFront(uint32_t id) = 0;   // slot 25
	virtual bool ChildToBack(cIGZWin *win) = 0;
	virtual bool ChildStepFront(cIGZWin *win) = 0;
	virtual bool ChildStepBack(cIGZWin *win) = 0;
	virtual bool MoveRelativeTo(cIGZWin *win, bool above) = 0;   // slot 30
	virtual bool ChildMoveRelative(cIGZWin *win, cIGZWin *relativeTo, bool above) = 0;
	virtual bool EnumChildren(uint32_t iid, EnumChildrenCallback callback, void *context) = 0;
	virtual bool SortChildren(SortChildrenCallback compare, void *context, bool all) = 0;
	virtual cIGZWin *GetChildWindowFromID(uint32_t id) = 0;
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id) = 0;
	virtual bool GetChildAs(uint32_t id, uint32_t iid, void **outPtr) = 0;
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **outPtr) = 0;
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t y) = 0;
	virtual cIGZWin *GetChildWindowFromPoint(int32_t x, int32_t y) = 0;
	virtual cIGZWin *GetChildWindowFromCursorPoint(int32_t x, int32_t y) = 0;   // slot 40
	virtual int32_t GetW() const = 0;
	virtual int32_t GetH() const = 0;
	virtual int32_t GetL() const = 0;
	virtual int32_t GetT() const = 0;
	virtual int32_t GetR() const = 0;
	virtual int32_t GetB() const = 0;
	virtual const cRZRect *GetArea() const = 0;   // slot 48
	virtual void GetArea(cRZRect &rect) const = 0;   // slot 47
	virtual const cRZRect *GetAreaAbsolute() const = 0;   // slot 50
	virtual void GetAreaAbsolute(cRZRect &rect) const = 0;   // slot 49
	virtual void SetW(int32_t width) = 0;
	virtual void SetH(int32_t height) = 0;
	virtual void SetSize(int32_t width, int32_t height) = 0;
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;   // slot 55
	virtual void SetArea(const cRZRect &rect) = 0;   // slot 54; 0x009D7D97 forwards to slot 55
	virtual void GZWinMoveTo(int32_t x, int32_t y) = 0;
	virtual void GZWinOffset(int32_t dx, int32_t dy) = 0;
	virtual bool FitRectToWindow(cRZRect &rect, int32_t margin) = 0;   // slot 58; 0x0099C3DF
	virtual void ScreenToWindowCoordinates(int32_t &x, int32_t &y) const = 0;
	virtual void WindowToScreenCoordinates(int32_t &x, int32_t &y) const = 0;   // slot 60
	virtual bool WindowToWindowCoordinates(cIGZWin *other, int32_t &x, int32_t &y) const = 0;
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y) = 0;
	virtual uint32_t GetID() const = 0;
	virtual void SetID(uint32_t id) = 0;
	virtual uint32_t GetInstanceID() const = 0;
	virtual bool SetInstanceID(uint32_t id) = 0;
	virtual bool GetFlag(uint32_t flag) const = 0;
	virtual uint32_t SetFlag(uint32_t flag, bool value) = 0;
	virtual void ShowWindow() = 0;
	virtual void HideWindow() = 0;   // slot 70
	virtual bool IsVisible() const = 0;
	virtual bool IsEnabled() const = 0;
	virtual cIGZString *GetCaption() const = 0;
	virtual cIGZString &SetCaption(const cIGZString &text) = 0;   // slot 74; gzcom-dll says bool; 0x0099BE54 returns what operator= of the string returns
	virtual cIGZWinKeyAccelerator *GetKeyboardAccelerator() = 0;
	virtual void SetKeyboardAccelerator(cIGZWinKeyAccelerator *accelerator) = 0;
	virtual bool AccelerateKeyboardMsg(const cGZMessage &msg) = 0;
	virtual uint32_t GetKeyEquivalent() = 0;
	virtual void SetKeyEquivalent(uint32_t value) = 0;
	virtual bool CheckKeyEquivalent(uint32_t key, uint32_t modifiers) = 0;   // slot 80
	virtual uint32_t MakeKeyEquivalent(uint32_t key, uint32_t modifiers) = 0;
	virtual cIGZWin *IsChildKeyEquivalent(uint32_t key, uint32_t modifiers) = 0;   // slot 82; gzcom-dll says bool; 0x0099D5F0 returns the window
	virtual bool ProcessCursorMessage(cGZMessage &msg) = 0;
	virtual void UpdateCursor() = 0;
	virtual void SetCursor(cIGZCursor *cursor, bool update) = 0;
	virtual void SetNotificationTarget(cIGZWin *target) = 0;
	virtual cIGZWin *GetNotificationTarget() = 0;
	virtual bool GZPaint() = 0;
	virtual bool Plot() = 0;
	virtual void CalcAbsoluteArea() = 0;   // slot 90
	virtual void InvalidateSelf() = 0;
	virtual void InvalidateSelfAndParents() = 0;
	virtual cIGZDrawContext *GetDrawContext() = 0;
	virtual cIGZBuffer *GetBufferToDrawTo() = 0;
	virtual void SetBufferToDrawTo() = 0;
	virtual void SetBufferToDrawToRecursive() = 0;
	virtual void SetAreaToDrawTo() = 0;
	virtual void SetAreaToDrawToRecursive() = 0;
	virtual const cRZRect *GetAreaToDrawTo() = 0;   // slot 99; 0x00477810 returns +0x24
	virtual bool PrivateBuffer(bool create) = 0;   // slot 100
	virtual cIGZBuffer *GetPrivateBuffer() = 0;
	virtual void GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue) = 0;   // slot 104
	virtual uint32_t GetFillColor() = 0;   // slot 103
	virtual bool GetFillColor(cRZColor &color) = 0;   // slot 102
	virtual void SetFillColor(uint8_t red, uint8_t green, uint8_t blue) = 0;   // slot 107
	virtual void SetFillColor(uint32_t nativeColor) = 0;   // slot 106; 0x0099BF1F: a colour in the format of the screen
	virtual bool SetFillColor(cRZColor color) = 0;   // slot 105; by value, see cRZColor.h
	virtual uint32_t MakeFillColor(uint8_t red, uint8_t green, uint8_t blue) = 0;
	virtual void SetFadeEffectPeriod(int32_t a, int32_t b) = 0;
	virtual void GetFadeEffectPeriod(int32_t &a, int32_t &b) = 0;   // slot 110
	virtual void SetShadeColor(cRZColor color) = 0;
	virtual void GetShadeColor(cRZColor &color) = 0;
	virtual bool GetParam(uint32_t key, cIGZVariant **variant) = 0;
	virtual bool SetParam(uint32_t key, cIGZVariant *variant) = 0;
	virtual bool EnumParams(EnumParamsCallback callback, void *context) = 0;
	virtual bool AddMessageFilter(cIGZWinMessageFilter *filter) = 0;
	virtual bool RemoveMessageFilter(cIGZWinMessageFilter *filter) = 0;
	virtual void SetSizeFromPoint(const cRZPoint &size) = 0;   // slot 118; SetSize(const cRZPoint &) in the Mac build; cl would put that name next to slot 53
	virtual void CenterWindowInRect(const cRZRect *rect) = 0;   // slot 120
	virtual void CenterWindowInRect(const cRZRect &rect) = 0;   // slot 119
	virtual bool IsPointInWindowWindowCoordinates(int32_t x, int32_t y) = 0;
	virtual uint32_t IsPointInWindowParentCoordinates(int32_t x, int32_t y) = 0;   // slot 122; gzcom-dll says bool; 0x0099C960 returns 32 bits
	virtual bool PlotComposite() = 0;
	virtual bool PlotPresent() = 0;
	virtual void SetFillColorRGB(uint32_t packed) = 0;   // slot 125; 0x0099BF6D
	virtual uint32_t GetFillColorRGB() = 0;
	virtual uint32_t ConvertPackedRGBToNative(uint32_t packed) = 0;
	virtual uint32_t ConvertNativeToPackedRGB(uint32_t color) = 0;
	virtual bool GZOnCharacter(uint8_t character) = 0;
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers) = 0;   // slot 130
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers) = 0;
	virtual bool GZOnSetFocus(cIGZWin *lostFocus) = 0;
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus) = 0;
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags) = 0;
	virtual bool GZOnMouseDownR(int32_t x, int32_t y, uint32_t flags) = 0;
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags) = 0;
	virtual bool GZOnMouseUpR(int32_t x, int32_t y, uint32_t flags) = 0;
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags) = 0;
	virtual bool GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta) = 0;
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture) = 0;   // slot 140
	virtual bool GZOnMouseEnter(cIGZWin *previous) = 0;
	virtual bool GZOnMouseExit(cIGZWin *next) = 0;
	virtual bool GZOnCommand(uint32_t command, uint32_t data) = 0;
	virtual bool SendMsg(cIGZWin *win, const cGZMessage &msg) = 0;   // slot 145
	virtual bool SendMsg(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3) = 0;   // slot 144
	virtual bool PostMsg(cIGZWin *win, const cGZMessage &msg) = 0;   // slot 147
	virtual bool PostMsg(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3) = 0;   // slot 146
};

#endif
