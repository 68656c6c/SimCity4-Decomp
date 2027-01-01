#ifndef SC4_CGZWINGEN_H
#define SC4_CGZWINGEN_H
// cGZWinGen (CLSID 0x4386D516): the framework's general window with frame, title bar and background, 0x128 bytes, which its factory 0x0099B74D allocates.
// Bases and virtual functions: the class tables 0x00ADC678 (152 slots, +0) and 0x00ADC5F8 (32 slots, +0xD8) that the constructor 0x0099B6A5 stores.
// Names of functions: the Mac build, or cIGZWinGen.h where that gives none, unless the line says otherwise; names of data members are ours. Layout: the constructor and the functions
// that use the members. Overloads stand in the order of cIGZWinGen.h.
#include <stddef.h>
#include <map>
#include "cGZWin.h"
#include "cIGZWinGen.h"
#include "cRZAutoRefCount.h"
#include "cRZRect.h"

class cGZWinGenTitleBar;   // the name is ours

class cGZWinGen : public cGZWin, public cIGZWinGen
{
public:
	cGZWinGen();   // 0x0099B6A5

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x00998F83
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E

	virtual bool DoMessage(cGZMessage &msg);   // 0x0099A276
	virtual bool Init();   // 0x0099AFA8
	virtual bool Shutdown();   // 0x0099A804
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x0099A0AF
	virtual bool IsPointInWindowScreenCoordinates(int32_t x, int32_t y);   // 0x00998FD7
	virtual cIGZString &SetCaption(const cIGZString &text);   // 0x00998FB0
	virtual void SetCursor(cIGZCursor *cursor, bool update);   // 0x00999B56
	virtual bool GZPaint();   // 0x009995E7
	virtual bool IsPointInWindowWindowCoordinates(int32_t x, int32_t y);   // 0x0099955D
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x00999832
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x00999004
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x0099A361
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);   // 0x00999039
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x0099A3A7
	virtual bool GZOnCommand(uint32_t command, uint32_t data);   // 0x00999896
	virtual ~cGZWinGen();   // 0x0099AF6E, slot 148 is 0x0099B485
	virtual bool vfn_0x25C(cIGZWinProc *proc);   // slot 151, 0x009990A5: passes its argument on to SetWinProc, whose result it returns

	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual uint32_t GetCLSID();   // 0x0099908D
	virtual bool GetWinGenFlag(int32_t flag) const;   // 0x00999055
	virtual bool SetWinGenFlag(int32_t flag, bool value);   // 0x0099B5BF
	virtual bool SetWinProc(cIGZWinProc *proc);   // 0x009998C8
	virtual cIGZWinProc *GetWinProc();   // 0x009DB800
	virtual bool GetWinProcAs(uint32_t riid, void **ppvObj);   // 0x00999093
	virtual bool GetUserArea(cRZRect *area);   // 0x00999065
	virtual bool SetUserArea(cRZRect *area);   // 0x00999079
	virtual bool SetBackgroundBitmap(uint32_t blitType, cIGZBuffer *buffer);   // 0x009990B0
	virtual bool GetBackgroundBitmap(uint32_t &blitType, cIGZBuffer **buffer);   // 0x0099911A
	virtual bool SetBackgroundBitmap(cIGZBuffer *buffer);   // 0x009990EC
	virtual bool GetBackgroundBitmap(cIGZBuffer **buffer);   // 0x00999131
	virtual bool SetBackgroundBlitType(uint32_t blitType);   // 0x00999159
	virtual bool GetBackgroundBlitType(uint32_t &blitType);   // 0x0099914B
	virtual bool SetUserData(uint32_t key, uint32_t value);   // 0x00999169
	virtual bool GetUserData(uint32_t key, uint32_t &value);   // 0x00999180
	virtual bool SetUserData(uint32_t value);   // 0x00945EAC
	virtual uint32_t GetUserData();   // 0x00999165
	virtual bool SetUserData(uint32_t key, cIGZUnknown *unknown2);   // 0x0099A90B
	virtual bool GetUserData(uint32_t key, uint32_t riid, void **ppvObj);   // 0x0099A5ED
	virtual bool RemoveUserData(uint32_t key);   // 0x0099A643
	virtual bool SetGutters(uint8_t unknown1, uint8_t unknown2);   // 0x0099919B
	virtual bool GetGutters(int32_t &unknown1, int32_t &unknown2);   // 0x009991AE
	virtual bool SetGutters(int8_t unknown1, int8_t unknown2, int8_t unknown3, int8_t unknown4);   // 0x009991C7
	virtual bool GetGutters(int32_t &unknown1, int32_t &unknown2, uint32_t &unknown3, uint32_t &unknown4);   // 0x009991D7
	virtual bool AddColorBar(int32_t unknown1, int32_t unknown2, int32_t unknown3, const cRZRect &unknown4);   // 0x009999BA
	virtual bool AddDividerH(int32_t unknown1, int32_t unknown2);   // 0x00999AFE
	virtual bool RemoveColorBar(int32_t unknown1);   // 0x00999204

	bool calc_user_area(int32_t width, int32_t height, cRZRect &area);   // 0x0099922F
	bool calc_win_area(const cRZRect &userArea, cRZRect &area);   // 0x009992AE
	bool destroy_title_bar();   // 0x0099933C
	bool kill_self(int32_t result);   // 0x009993F7
	bool layout_color_bars();   // 0x00999BDD, the name is ours: 0x00999B84 calls AutoSize for each cIGZWinFlatRect child, with the area of the window less the gutters
	int32_t calc_size_mode(int32_t x, int32_t y);   // 0x00999C15
	bool on_layout();   // 0x00999D43
	bool create_side_bar();   // 0x00999EB9
	bool create_title_bar();   // 0x0099A96E

protected:
	typedef std::map<uint32_t, cRZAutoRefCount<cIGZUnknown> > UserDataMap;

	uint32_t genFlags;                        // +0xDC, GetWinGenFlag
	int32_t sizeMode;                         // +0xE0, what calc_size_mode gave when the button went down; 0 outside a drag
	int32_t cursorSizeMode;                   // +0xE4, the size mode whose cursor is shown
	int32_t minWidth;                         // +0xE8, SetArea makes the window no smaller
	int32_t minHeight;                        // +0xEC, SetArea makes the window no smaller
	cGZWinGenTitleBar *titleBar;              // +0xF0
	uint32_t backgroundBlitType;              // +0xF4, 0 tiled, 1 plain, 2 edge image (0x009995E7)
	cIGZBuffer *background;                   // +0xF8
	cRZRect userArea;                         // +0xFC
	cIGZWinProc *winProc;                     // +0x10C, GetWinProc
	uint32_t userData;                        // +0x110, GetUserData without a key
	uint8_t gutterX;                          // +0x114
	uint8_t gutterY;                          // +0x115
	cRZAutoRefCount<cIGZCursor> baseCursor;   // +0x118, the cursor of SetCursor
	UserDataMap userDataByKey;                // +0x11C, constructor 0x0092E6C9

	friend struct cGZWinGenLayout;
};

struct cGZWinGenLayout
{
	typedef char AtGenFlags[offsetof(cGZWinGen, genFlags) == 0xDC ? 1 : -1];
	typedef char AtTitleBar[offsetof(cGZWinGen, titleBar) == 0xF0 ? 1 : -1];
	typedef char AtUserArea[offsetof(cGZWinGen, userArea) == 0xFC ? 1 : -1];
	typedef char AtWinProc[offsetof(cGZWinGen, winProc) == 0x10C ? 1 : -1];
	typedef char AtBaseCursor[offsetof(cGZWinGen, baseCursor) == 0x118 ? 1 : -1];
	typedef char AtUserDataByKey[offsetof(cGZWinGen, userDataByKey) == 0x11C ? 1 : -1];
	typedef char Size[sizeof(cGZWinGen) == 0x128 ? 1 : -1];
};

#endif
