#ifndef SC4_CGZWIN_H
#define SC4_CGZWIN_H
// cGZWin: the framework's window, base of nearly all windows (constructor 0x0099D938, vtable 0x00ADC8D8, 151 slots, 0xD8 bytes).
// The first 148 slots are cIGZWin; the destructor and two more are its own. Members with an address or a slot are
// functions of the program, names without a known original are ours. Origin of the interface names: cIGZWin.h.
#include <stddef.h>
#include <list>
#include <map>
#include "gzcom.h"
#include "cIGZWin.h"
#include "cIGZWinMessageFilter.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"

class cIGZCursorManager;

// the children, with a count of walks in progress: a list replaced while it
// is being walked is freed by the last unlock_child_list_read()
struct cGZWinChildList
{
	cGZWinChildList();                              // 0x0099D2E7
	cGZWinChildList(const cGZWinChildList &other);  // 0x0099D922

	std::list<cIGZWin *> children;
	int32_t lockCount;
};

class cGZWin : public cIGZWin
{
public:
	cGZWin();                                            // 0x0099D938
	cGZWin(cIGZWinMgr *manager, cIGZKeyboard *keys);     // 0x0099DA5A

	typedef std::list<cIGZWin *>::iterator ChildIterator;
	typedef std::list<cIGZWin *>::const_iterator ChildConstIterator;
	typedef std::map<uint32_t, cIGZVariant *> ParamMap;
	typedef std::list<cRZAutoRefCount<cIGZWinMessageFilter> > FilterList;

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);   // 0x0099CCF0
	virtual bool Init();   // 0x0099C2C3
	virtual bool Shutdown();   // 0x0099D2FE
	virtual cIGZWinMgr *GetWindowManager();   // 0x009D7E63
	virtual bool SetWindowManager(cIGZWinMgr *winMgr);   // 0x0099CA0B
	virtual cIGZKeyboard *GetKeyboard();   // 0x009C32AC
	virtual bool SetKeyboard(cIGZKeyboard *keyboard);   // 0x0099BF01
	virtual cIGZWin *GetMainWindow();   // 0x0099BE2A
	virtual cIGZWin *GetParentWin();   // 0x0099B7EE
	virtual bool SetParentWin(cIGZWin *win);   // 0x0099B7F2
	virtual int32_t GetChildCount();   // 0x0099DDB3
	virtual bool ChildAdd(cIGZWin *win);   // 0x0099EA66
	virtual bool ChildRemove(cIGZWin *win);   // 0x0099EA6B
	virtual bool ChildDelete(cIGZWin *win);   // 0x0099B833
	virtual bool ChildDeleteAbsolute(cIGZWin *win);   // 0x0099E344
	virtual bool ChildDeleteAll();   // 0x0099DD6F
	virtual bool ChildExists(cIGZWin *win);   // 0x0099DDD5
	virtual bool ChildExists(uint32_t id);   // 0x0099DE2A
	virtual bool IsWinInParentChain(cIGZWin *win);   // 0x0099B929
	virtual bool IsWinInChildChain(cIGZWin *win);   // 0x0099E03E
	virtual bool PullToFront();   // 0x0099B856
	virtual bool SendToBack();   // 0x0099B86B
	virtual bool ChildToFront(cIGZWin *win);   // 0x0099E3A8
	virtual bool ChildToFront(uint32_t id);   // 0x0099B83B
	virtual bool ChildToBack(cIGZWin *win);   // 0x0099E457
	virtual bool ChildStepFront(cIGZWin *win);   // 0x0099E4B7
	virtual bool ChildStepBack(cIGZWin *win);   // 0x0099E525
	virtual bool MoveRelativeTo(cIGZWin *win, bool above);   // 0x0099B880
	virtual bool ChildMoveRelative(cIGZWin *win, cIGZWin *relativeTo, bool above);   // 0x0099E594
	virtual bool EnumChildren(uint32_t iid, EnumChildrenCallback callback, void *context);   // 0x0099D708
	virtual bool SortChildren(SortChildrenCallback compare, void *context, bool all);   // 0x0099E0D6
	virtual cIGZWin *GetChildWindowFromID(uint32_t id);   // 0x0099DE74
	virtual cIGZWin *GetChildWindowFromIDRecursive(uint32_t id);   // 0x0099DEC4
	virtual bool GetChildAs(uint32_t id, uint32_t iid, void **outPtr);   // 0x0099B8AB
	virtual bool GetChildAsRecursive(uint32_t id, uint32_t iid, void **outPtr);   // 0x0099B8D0
	virtual cIGZWin *GetWindowFromPoint(int32_t x, int32_t y);   // 0x0099BE3A
	virtual cIGZWin *GetChildWindowFromPoint(int32_t x, int32_t y);   // 0x0099DF28
	virtual cIGZWin *GetChildWindowFromCursorPoint(int32_t x, int32_t y);   // 0x0099DFA9
	virtual int32_t GetW() const;   // 0x0099C81B
	virtual int32_t GetH() const;   // 0x0099C82A
	virtual int32_t GetL() const;   // 0x0099BC53
	virtual int32_t GetT() const;   // 0x00994EE4
	virtual int32_t GetR() const;   // 0x0099BC5A
	virtual int32_t GetB() const;   // 0x0099BC61
	virtual const cRZRect *GetArea() const;   // 0x0099BCE1
	virtual void GetArea(cRZRect &rect) const;   // 0x0099BCEC
	virtual const cRZRect *GetAreaAbsolute() const;   // 0x0099BCE8
	virtual void GetAreaAbsolute(cRZRect &rect) const;   // 0x0099BD01
	virtual void SetW(int32_t width);   // 0x0099BC68
	virtual void SetH(int32_t height);   // 0x0099BC8F
	virtual void SetSize(int32_t width, int32_t height);   // 0x0099BCB6
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x0099C837
	virtual void SetArea(const cRZRect &rect);   // 0x009D7D97
	virtual void GZWinMoveTo(int32_t x, int32_t y);   // 0x0099C8C5
	virtual void GZWinOffset(int32_t dx, int32_t dy);   // 0x0099BD27
	virtual bool FitRectToWindow(cRZRect &rect, int32_t margin);   // 0x0099C3DF
	virtual void ScreenToWindowCoordinates(int32_t &x, int32_t &y) const;   // 0x0099BD73
	virtual void WindowToScreenCoordinates(int32_t &x, int32_t &y) const;   // 0x0099BD5E
	virtual bool WindowToWindowCoordinates(cIGZWin *other, int32_t &x, int32_t &y) const;   // 0x0099B8F5
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);   // 0x0099C97C
	virtual uint32_t GetID() const;   // 0x0099BE66
	virtual void SetID(uint32_t id);   // 0x0099BE5C
	virtual uint32_t GetInstanceID() const;   // 0x0099BE79
	virtual bool SetInstanceID(uint32_t id);   // 0x0099BE6A
	virtual bool GetFlag(uint32_t flag) const;   // 0x0099BDBB
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x0099DB6B
	virtual void ShowWindow();   // 0x0099D1AA
	virtual void HideWindow();   // 0x0099D1EA
	virtual bool IsVisible() const;   // 0x0099BDCE
	virtual bool IsEnabled() const;   // 0x0099BDD9
	virtual cIGZString *GetCaption() const;   // 0x0099BE50
	virtual cIGZString &SetCaption(const cIGZString &text);   // 0x0099BE54
	virtual cIGZWinKeyAccelerator *GetKeyboardAccelerator();   // 0x0099B951
	virtual void SetKeyboardAccelerator(cIGZWinKeyAccelerator *accelerator);   // 0x0099B955
	virtual bool AccelerateKeyboardMsg(const cGZMessage &msg);   // 0x0099B980
	virtual uint32_t GetKeyEquivalent();   // 0x0099BE80
	virtual void SetKeyEquivalent(uint32_t value);   // 0x0099BE87
	virtual bool CheckKeyEquivalent(uint32_t key, uint32_t modifiers);   // 0x0099BE94
	virtual uint32_t MakeKeyEquivalent(uint32_t key, uint32_t modifiers);   // 0x0099BEB6
	virtual cIGZWin *IsChildKeyEquivalent(uint32_t key, uint32_t modifiers);   // 0x0099D5F0
	virtual bool ProcessCursorMessage(cGZMessage &msg);   // 0x0099D40B
	virtual void UpdateCursor();   // 0x0099C468
	virtual void SetCursor(cIGZCursor *cursor, bool update);   // 0x0099B993
	virtual void SetNotificationTarget(cIGZWin *target);   // 0x0099BE42
	virtual cIGZWin *GetNotificationTarget();   // 0x0099BE4C
	virtual bool GZPaint();   // 0x00949ADE
	virtual bool Plot();   // 0x0099BA07
	virtual void CalcAbsoluteArea();   // 0x0099DCE4
	virtual void InvalidateSelf();   // 0x0099BECC
	virtual void InvalidateSelfAndParents();   // 0x0099BED1
	virtual cIGZDrawContext *GetDrawContext();   // 0x0099BEF9
	virtual cIGZBuffer *GetBufferToDrawTo();   // 0x0099BEFD
	virtual void SetBufferToDrawTo();   // 0x0099C6F8
	virtual void SetBufferToDrawToRecursive();   // 0x0099D57E
	virtual void SetAreaToDrawTo();   // 0x0099CF6A
	virtual void SetAreaToDrawToRecursive();   // 0x0099D5B7
	virtual const cRZRect *GetAreaToDrawTo();   // 0x00477810
	virtual bool PrivateBuffer(bool create);   // 0x0099EA70
	virtual cIGZBuffer *GetPrivateBuffer();   // 0x009D419D
	virtual void GetFillColor(uint8_t &red, uint8_t &green, uint8_t &blue);   // 0x0099BFC9
	virtual uint32_t GetFillColor();   // 0x0099BF7A
	virtual bool GetFillColor(cRZColor &color);   // 0x0099CA1E
	virtual void SetFillColor(uint8_t red, uint8_t green, uint8_t blue);   // 0x0099BFAC
	virtual void SetFillColor(uint32_t nativeColor);   // 0x0099BF1F
	virtual bool SetFillColor(cRZColor color);   // 0x0099BF5E
	virtual uint32_t MakeFillColor(uint8_t red, uint8_t green, uint8_t blue);   // 0x0099BADC
	virtual void SetFadeEffectPeriod(int32_t a, int32_t b);   // 0x0099C25F
	virtual void GetFadeEffectPeriod(int32_t &a, int32_t &b);   // 0x0099C276
	virtual void SetShadeColor(cRZColor color);   // 0x0099CA91
	virtual void GetShadeColor(cRZColor &color);   // 0x0099CA9E
	virtual bool GetParam(uint32_t key, cIGZVariant **variant);   // 0x0099D388
	virtual bool SetParam(uint32_t key, cIGZVariant *variant);   // 0x0099D7C8
	virtual bool EnumParams(EnumParamsCallback callback, void *context);   // 0x0099D252
	virtual bool AddMessageFilter(cIGZWinMessageFilter *filter);   // 0x0099D832
	virtual bool RemoveMessageFilter(cIGZWinMessageFilter *filter);   // 0x0099D865
	virtual void SetSizeFromPoint(const cRZPoint &size);   // 0x0099BD13
	virtual void CenterWindowInRect(const cRZRect *rect);   // 0x0099C303
	virtual void CenterWindowInRect(const cRZRect &rect);   // 0x0099C373
	virtual bool IsPointInWindowWindowCoordinates(int32_t x, int32_t y);   // 0x0099C8F5
	virtual uint32_t IsPointInWindowParentCoordinates(int32_t x, int32_t y);   // 0x0099C960
	virtual bool PlotComposite();   // 0x0099E62D
	virtual bool PlotPresent();   // 0x0099C498
	virtual void SetFillColorRGB(uint32_t packed);   // 0x0099BF6D
	virtual uint32_t GetFillColorRGB();   // 0x0099BFA5
	virtual uint32_t ConvertPackedRGBToNative(uint32_t packed);   // 0x0099BB08
	virtual uint32_t ConvertNativeToPackedRGB(uint32_t color);   // 0x0099BB5A
	virtual bool GZOnCharacter(uint8_t character);   // 0x0093878E
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x0093877E
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x0093877E
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);   // 0x0099CF49
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);   // 0x0093878E
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x009378BC
	virtual bool GZOnMouseDownR(int32_t x, int32_t y, uint32_t flags);   // 0x009378BC
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);   // 0x009378BC
	virtual bool GZOnMouseUpR(int32_t x, int32_t y, uint32_t flags);   // 0x009378BC
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x009378BC
	virtual bool GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta);   // 0x00938789
	virtual bool GZOnCaptureChanged(cIGZWin *oldCapture, cIGZWin *newCapture);   // 0x0093877E
	virtual bool GZOnMouseEnter(cIGZWin *previous);   // 0x0093878E
	virtual bool GZOnMouseExit(cIGZWin *next);   // 0x0093878E
	virtual bool GZOnCommand(uint32_t command, uint32_t data);   // 0x0093877E
	virtual bool SendMsg(cIGZWin *win, const cGZMessage &msg);   // 0x0099BFEC
	virtual bool SendMsg(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3);   // 0x0099CA2F
	virtual bool PostMsg(cIGZWin *win, const cGZMessage &msg);   // 0x0099C011
	virtual bool PostMsg(cIGZWin *win, uint32_t type, uint32_t data1, uint32_t data2, uint32_t data3);   // 0x0099CA60
	virtual ~cGZWin();                                             // slot 148
	virtual bool IsTransparentAt(int32_t x, int32_t y);            // slot 149, 0x0099BBBE, our name
	virtual bool SetSurfaceSize(int32_t width, int32_t height);    // slot 150, 0x0099D0ED, our name

	bool UpdateDrawArea();   // 0x0099C7BA
	void set_fade_state(uint32_t target, int32_t period);   // 0x0099CAAD
	bool set_private_buffer_transparency(bool enable);   // 0x0099BA92
	bool child_private_buffers(bool visible);   // 0x0099D645
	cGZWinChildList *DetachChildList();   // 0x0099E08F
	bool AddChild(cIGZWin *win);   // 0x0099E207
	bool RemoveChild(cIGZWin *win);   // 0x0099E2BD
	cGZWinChildList *lock_child_list_read();   // 0x0099B94A
	static bool CompareIDs(cIGZWin *a, cIGZWin *b, void *context);   // 0x0099BC0E
	bool IsInitialized();   // 0x0099BC31
	uint32_t SetInitialized(bool value);   // 0x0099BC3F
	void SetMemberA0(uint32_t a, uint32_t b);   // 0x0099BDA4
	cIGZWin *SetFocus();   // 0x0099BDE4, cIGZWinMgr::GZSetFocus
	cIGZWin *GetFocus();   // 0x0099BDF3, cIGZWinMgr::GZGetFocus
	bool CaptureMouse();   // 0x0099BDFE, cIGZWinMgr::GZSetCapture; our name, perhaps GZSetCapture
	bool IsMouseCaptured();   // 0x0099BE0A, is it this window that cIGZWinMgr::GZGetCapture returns; our name, perhaps GZAmCapturing
	bool ReleaseMouse();   // 0x0099BE1E, cIGZWinMgr::GZReleaseCapture; our name, perhaps GZReleaseCapture
	bool IsWindowValid(cIGZWin *win);   // 0x0099BE32
	cIGZCursorManager *GetCursorManager();   // 0x0099BF14
	void unlock_child_list_read(cGZWinChildList *list);   // 0x0099D3D2
	void InvalidateAllParents();    // 0x0099B7BD
	bool SetFocusTo(cIGZWin *win);    // 0x0099C9DF
	void fade_advance();         // 0x0099C026, one step of set_fade_state
	bool fade_in_progress();     // 0x0099C20D
	bool fill_private_buffer_with_transparent_color();   // 0x0099BA3E

protected:
	cIGZWinMgr *winMgr;                       // +0x04
	cIGZKeyboard *keyboard;                   // +0x08
	uint32_t refCount;                        // +0x0C
	uint32_t id;                              // +0x10
	cRZRect areaAbsolute;                     // +0x14
	cRZRect rect24;                           // +0x24, GetAreaToDrawTo
	cRZRect rect34;                           // +0x34
	cGZWinChildList *childList;               // +0x44
	cIGZWin *parent;                          // +0x48
	cIGZWin *notificationTarget;              // +0x4C
	cRZString caption;                        // +0x50
	cIGZBuffer *surface;                      // +0x64, GetPrivateBuffer
	cIGZBuffer *member68;                     // +0x68, GetBufferToDrawTo
	cIGZDrawContext *member6C;                // +0x6C, GetDrawContext (the buffer's drawing context)
	bool dirty;                               // +0x70
	bool suppressPresent;                     // +0x71
	uint8_t unknown72[2];
	cIGZCursor *cursor;                       // +0x74
	cIGZWinKeyAccelerator *keyAccelerator;    // +0x78
	ParamMap params;                          // +0x7C
	FilterList filters;                       // +0x88
	FilterList pendingFilters;                // +0x8C (removed while the filters run)
	bool iteratingFilters;                    // +0x90
	uint8_t unknown91[3];
	int32_t fadeA;                            // +0x94
	int32_t fadeB;                            // +0x98
	uint32_t keyEquivalent;                   // +0x9C
	uint32_t unknownA0;
	uint32_t unknownA4;
	cRZRect area;                             // +0xA8
	cRZRect rectB8;                           // +0xB8
	uint32_t flags;                           // +0xC8
	uint32_t instanceID;                      // +0xCC
	cRZColor shadeColor;                      // +0xD0
	uint32_t fillColor;                       // +0xD4 (0xAARRGGBB)

	friend struct cGZWinLayout;
};

struct cGZWinLayout
{
	typedef char AtChildList[offsetof(cGZWin, childList) == 0x44 ? 1 : -1];
	typedef char AtCaption[offsetof(cGZWin, caption) == 0x50 ? 1 : -1];
	typedef char AtSurface[offsetof(cGZWin, surface) == 0x64 ? 1 : -1];
	typedef char AtParams[offsetof(cGZWin, params) == 0x7C ? 1 : -1];
	typedef char AtFadeA[offsetof(cGZWin, fadeA) == 0x94 ? 1 : -1];
	typedef char AtArea[offsetof(cGZWin, area) == 0xA8 ? 1 : -1];
	typedef char AtFillColor[offsetof(cGZWin, fillColor) == 0xD4 ? 1 : -1];
	typedef char Size[sizeof(cGZWin) == 0xD8 ? 1 : -1];
};

#endif
