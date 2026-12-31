// flags: o1
// cGZWin (name inferred): the framework's window base class behind the game's
// windows (its constructor is 0x0099D938, its own vtable 0x00ADC8D8), over the
// 148 slots of cIGZWin. Slot names follow gzcom-dll's cIGZWin where
// the code confirms them, else what the code does.
#include <stddef.h>
#include <time.h>
#include <list>
#include <map>
#include <algorithm>
#include "gzcom.h"
#include <vector>
#include "cRZAutoRefCount.h"

#include <string>
#include "cIGZString.h"
#include "cRZRect.h"
#include "cGZWin.h"
#include "cIGZBuffer.h"
#include "cIGZCursor.h"
#include "cIGZDrawContext.h"
#include "cIGZDrawSystem.h"
#include "cIGZGraphicSystem.h"
#include "cIGZWinCtrlMgr.h"
#include "cIGZWinKeyAccelerator.h"
#include "cIGZWinMgr.h"
#include "models/RZSysServPtr.h"
#include "cIGZCOM.h"
#include "cIGZFont.h"

typedef cRZSysServPtrGame<cIGZGraphicSystem, 0x0073283C, 0xC416025C> cGraphicSystemPtr;      // 0x00449560
typedef cRZSysServPtrGame<cIGZDrawSystem, 0x4B2EA3B3, 0xEB2EA3CB> cSurfaceFactoryPtr;   // 0x00449720

#include <string>
#include <algorithm>
#include "cFileListColumn.h"
#include "cAllocTemp.h"
#include "cBrowserEntryB.h"
#include "cFileBrowserFieldM.h"
#include "cFilterSetVec2.h"
#include "cIGZWinFileBrowser.h"
#include "cRZDirectory.h"
#pragma warning(disable: 4716)

// ---- cGZWinFileBrowser_009A330C (name from the Mac build symbols; interface ID
// 0x3AA52E64 = cIGZWinFileBrowser): a file-chooser window. Like cGZWinBtn the
// interface is the FIRST base (cIGZWinFileBrowser at +0, cGZWin at +4, own
// members from +0xDC). cGZWin overrides are compiled with `this` at +4; the
// interface side is named after the Mac symbols where the code agrees with
// them (inferred), else numbered by vtable slot.

// (the interface's selection record, filled by slot 90)
struct cGZFileBrowserSelection
{
	uint32_t a;
	uint32_t b;
	cIGZString *c;
	cIGZString *d;
	cIGZString *e;
};

void __cdecl RZSTLFree_009A330C(void *p);   // 0x0090CF63
struct cPtrVec_009A330C
{
	uint32_t *start, *finish, *end;
	cPtrVec_009A330C() : start(0), finish(0), end(0) {}
	~cPtrVec_009A330C() { if (start) RZSTLFree_009A330C(start); }
};
struct cControls_009A330C
{
	__forceinline cControls_009A330C() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3_009A330C
{
	__forceinline cGutters3_009A330C() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cStr20_009A330C { uint8_t d[0x14]; };
struct cVec148_009A330C { cVec148_009A330C() : a(0), b(0), c(0) {} cStr20_009A330C *a, *b, *c; ~cVec148_009A330C(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count_009A330C() const { return b - a; } };
struct cDriveEntry_009A330C;
struct cBrowserEntryC_009A330C
{
	cBrowserEntryC_009A330C();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};
class cGZWinFileBrowser_009A330C : public cIGZWinFileBrowser, public cGZWin
{
public:
	cGZWinFileBrowser_009A330C();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual ~cGZWinFileBrowser_009A330C();
	virtual cIGZWin *AsIGZWin();
	virtual void EndDialog(uint32_t code);
	virtual void SetFlagBits(uint32_t flag);
	virtual void SetFlagsAll(uint32_t flags);
	virtual void ClearFlagBits(uint32_t flag);
	virtual bool IsFlagBitSet(uint32_t flag);
	virtual uint32_t GetFlagBits();
	virtual cIGZWin *GetChildControl(uint32_t id);
	virtual void EnableChildControl(uint32_t id, bool enable);
	virtual void SetIconBuffer(uint32_t index, cIGZBuffer *buffer);
	virtual void SetButtonBuffer(uint32_t index, cIGZBuffer *buffer);
	virtual bool GetDirectoryTextA(cIGZString *out);
	virtual bool Slot15(cIGZString *path);
	virtual bool GetDirectoryTextB(cIGZString *out);
	virtual bool SetCurrentDirectoryLocation(cIGZString *path);
	virtual bool Slot18(cGZFileBrowserSelection *out);
	virtual bool Slot19(uint32_t a);
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex);
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex);
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex);
	virtual bool Slot24(uint32_t value, uint32_t filterIndex);
	virtual bool Refresh();
	virtual bool SetCurrentFilterSet(uint32_t index);
	virtual bool GetDefaultSelection(uint32_t *id, cIGZString *a, cIGZString *b);
	virtual bool SetDefaultSelection(uint32_t id, cIGZString *a, cIGZString *b);
	virtual bool SetNewDirectoryName(cIGZString *name);
	virtual void Slot30();
	virtual bool Slot31(cIGZString *path);
	virtual void Slot32();
	virtual bool Slot33(cIGZString *path);
	virtual bool GetFileSort(uint32_t *column, uint32_t *direction);
	virtual bool SetFileSort(uint32_t column, uint32_t direction);
	virtual bool GetDirectorySort(uint32_t *direction);
	virtual bool SetDirectorySort(uint32_t direction);
	virtual bool GetFileListLayout3(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool GetFileListLayout2(uint32_t *order, uint32_t *count);
	virtual bool SetFileListLayout3(uint32_t a, uint32_t b, uint32_t c);
	virtual bool SetFileListLayout2(uint32_t *order, uint32_t count);
	virtual cIGZFont *GetNameFieldFont();
	virtual uint32_t GetNameFieldColors(int32_t index);
	virtual int32_t GetNameFieldAlignment();
	virtual bool SetNameFieldFont(cIGZFont *font);
	virtual bool SetNameFieldColors(int32_t index, uint32_t color);
	virtual bool SetNameFieldAlignment(int8_t alignment);
	virtual cIGZFont *GetTypeFieldFont();
	virtual uint32_t GetTypeFieldColors(int32_t index);
	virtual int32_t GetTypeFieldAlignment();
	virtual bool SetTypeFieldFont(cIGZFont *font);
	virtual bool SetTypeFieldColors(int32_t index, uint32_t color);
	virtual bool SetTypeFieldAlignment(int8_t alignment);
	virtual cIGZFont *GetDriveFieldFont();
	virtual uint32_t GetDriveFieldColors(int32_t index);
	virtual int32_t GetDriveFieldAlignment();
	virtual bool SetDriveFieldFont(cIGZFont *font);
	virtual bool SetDriveFieldColors(int32_t index, uint32_t color);
	virtual bool SetDriveFieldAlignment(int8_t alignment);
	virtual uint32_t GetIconColumnWidth();
	virtual bool SetIconColumnWidth(uint32_t width);
	virtual uint32_t GetTypeColumnWidth();
	virtual bool SetTypeColumnWidth(uint32_t width);
	virtual uint32_t GetRowHeight();
	virtual bool SetRowHeight(uint32_t height);
	virtual bool GetLineGrid(bool *enabled, uint32_t *color);
	virtual bool SetLineGrid(bool enabled, uint32_t color);
	virtual bool GetColumnGrid(bool *enabled, uint32_t *color);
	virtual bool SetColumnGrid(bool enabled, uint32_t color);
	virtual bool GetHighlightColor(uint32_t *a, uint32_t *b);
	virtual bool SetHighlightColor(uint32_t a, uint32_t b);
	virtual bool GetGutters(uint32_t *a, uint32_t *b, uint32_t *c);
	virtual bool SetGutters(uint32_t a, uint32_t b, uint32_t c);
	virtual cIGZFont *GetDefaultFont();
	virtual bool SetDefaultFont(cIGZFont *font);
	virtual bool GetParentDirectoryText(cIGZString *out);
	virtual bool SetParentDirectoryText(cIGZString *text);
	virtual bool GetOutlineUse();
	virtual bool SetOutlineUse(bool use);
	virtual uint32_t GetDriveListSize();
	virtual bool SetDriveListSize(uint32_t size);
	virtual uint32_t GetBackgroundColor();
	virtual bool SetBackgroundColor(uint32_t color);
	virtual cIGZBuffer *GetBackgroundImage();
	virtual bool SetBackgroundImage(cIGZBuffer *image);
	virtual bool GetBackgroundTransparent();
	virtual void SetBackgroundTransparent(bool transparent);
	virtual bool Slot88();
	virtual void FinalRelease();
	virtual bool GetSelectionInternal(cGZFileBrowserSelection *out);
	virtual bool Slot91();
	virtual void Slot92();
	virtual bool Slot93();
	virtual void Slot94();
	virtual bool Slot95();
	virtual void Slot96();
	virtual void Slot97();
	virtual void Slot98();
	virtual bool Slot99();
	virtual bool Slot100(uint32_t a);
	virtual bool Slot101(uint32_t a);
	virtual bool Slot102(uint32_t a);
	virtual bool Slot103(uint32_t a);
	virtual bool Slot104();
	virtual bool Slot105();
	virtual bool LayoutControls();
	bool ClearFilterSets_009A330C();   // 0x009A35F9
	void SelectFirstDrive_009A330C();   // 0x009A32AB
	bool GoToParentDirectory_009A330C();   // 0x009A2BC4
	bool ActivateEntry_009A330C(uint32_t index);   // 0x009A3447
	int32_t FindRowByText_009A330C(cRZString *text);   // 0x009A2CCF
	bool LoadIconSlot_009A330C(uint32_t index);   // 0x009A0EAD
	bool MakeButtonImage_009A330C(cIGZBuffer **out);   // 0x009A0FEE
	void PaintIconPlaceholder_009A330C(uint32_t index, cIGZBuffer *surf, cRZRect *rect);   // 0x0099EF11

protected:
	cPtrVec_009A330C entries;                       // +0xDC
	cControls_009A330C controls;                    // +0xE8 .. +0x11C
	uint8_t controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVec2 filterSets;             // +0x13C (a vector of 12-byte entries)
	cVec148_009A330C vec148;                        // +0x148
	uint32_t currentFilterSet;             // +0x154
	std::list<cDriveEntry_009A330C *> list158;                      // +0x158 (std::list)
	uint8_t byte15C;                       // +0x15C
	uint8_t pad15D[3];
	uint32_t dialogFlags;                  // +0x160
	uint32_t gutter0, gutter1, gutter2;    // +0x164
	cBrowserStringM currentDirectory;      // +0x170
	cBrowserStringM string184;             // +0x184
	uint32_t selectionId;                  // +0x198
	uint32_t unknown19C;                   // +0x19C
	cBrowserStringM defaultSelection;      // +0x1A0
	cRZString parentDirectoryText;         // +0x1B4
	cRZString newDirectoryName;            // +0x1C8
	cFileListColumn columns[6];            // +0x1DC
	uint32_t rowHeight;                    // +0x224
	uint32_t columnCount;                  // +0x228
	uint32_t unknown22C;                   // +0x22C
	uint32_t driveListSize;                // +0x230
	uint32_t unknown234;                   // +0x234
	cFileBrowserFieldM field0, field1, field2, field3;   // +0x238 (name, type, ?, drive)
	cIGZFont *defaultFont;                 // +0x2C8
	cIGZBuffer *iconBuffers[7];            // +0x2CC
	uint32_t unknown2E8;                   // +0x2E8
	uint32_t unknown2EC;                   // +0x2EC
	cIGZBuffer *buttonBuffers[4];          // +0x2F0
	uint32_t lineGridColor;                // +0x300 (0x40000000: off)
	uint32_t columnGridColor;              // +0x304
	bool outlineUse;                    // +0x308
	uint8_t bgOpaque;                 // +0x309
	uint8_t pad30A[2];
	uint32_t bgColor;                      // +0x30C
	cIGZBuffer *bgImage;                   // +0x310
	uint32_t unknown314;                   // +0x314
	uint32_t unknown318;                   // +0x318
	uint8_t layoutDirty;                   // +0x31C
	uint8_t pad31D[3];
	cBrowserEntryB selected;               // +0x320
};

struct cDriveEntry_009A330C
{
	cDriveEntry_009A330C();   // 0x009A1F25
	cRZString name;
	uint32_t type;
	cIGZBuffer *icon;
	uint32_t extra;
};
// The kinds EnumDrives_009A330C reports. The type and its names are inferred: with std::list<uint32_t> the list
// ctor/dtor calls bind to other copies (0x0093F7EB, 0x0096EDBC), so the element is a distinct 4-byte type.
enum eDriveKind_009A330C
{
	kDriveKind1 = 1,
	kDriveKind2 = 2,
	kDriveKind3 = 3,
	kDriveKind5 = 5
};
void __cdecl EnumDrives_009A330C(std::list<cRZString> *names, std::list<eDriveKind_009A330C> *types);   // 0x0091B585 (name inferred)

#pragma code_seg(".text$009A330C")
bool cGZWinFileBrowser_009A330C::Slot93()
{
	cRZDirectory dir(cRZString(), false, false, false);
	std::list<cRZString> names;
	std::list<eDriveKind_009A330C> types;
	EnumDrives_009A330C(&names, &types);
	std::list<cRZString>::iterator name = names.begin();
	std::list<cRZString>::iterator end = names.end();
	std::list<eDriveKind_009A330C>::iterator type = types.begin();
	for (; name != end; ++name, ++type)
	{
		cDriveEntry_009A330C *entry = new cDriveEntry_009A330C;
		switch (*type)
		{
		case kDriveKind1:
			entry->type = 0;
			entry->icon = iconBuffers[3];
			entry->extra = 0;
			break;
		case kDriveKind2:
			entry->type = 1;
			entry->icon = iconBuffers[6];
			entry->extra = 0;
			break;
		case kDriveKind3:
			entry->type = 2;
			entry->icon = iconBuffers[5];
			entry->extra = 0;
			break;
		case kDriveKind5:
			entry->type = 3;
			entry->icon = iconBuffers[4];
			entry->extra = 0;
			break;
		default:
			entry->type = 4;
			entry->icon = iconBuffers[3];
			entry->extra = 0;
			break;
		}
		const cRZString &text = *name;
		if (text.size() >= 2)
		{
			entry->name.assign(text.begin(), text.begin() + 2);
			list158.push_back(entry);
		}
	}
	return true;
}
#pragma code_seg()
