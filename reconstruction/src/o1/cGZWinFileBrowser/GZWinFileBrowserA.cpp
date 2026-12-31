// flags: o1
// A window over the framework's base class cGZWin (cGZWin.h) and its interface cIGZWin.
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
#include "cList158.h"
#pragma warning(disable: 4716)

// ---- cGZWinFileBrowser (name from the Mac build symbols; interface ID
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

void __cdecl RZSTLFree(void *p);   // 0x0090CF63
struct cPtrVec
{
	uint32_t *start, *finish, *end;
	cPtrVec() : start(0), finish(0), end(0) {}
	~cPtrVec() { if (start) RZSTLFree(start); }
};
struct cControls
{
	__forceinline cControls() { p[0] = 0; p[1] = 0; p[2] = 0; p[3] = 0; p[4] = 0; p[5] = 0; p[6] = 0; p[7] = 0; p[8] = 0; p[9] = 0; p[10] = 0; p[11] = 0; p[12] = 0; }
	cIGZUnknown *&operator[](int i) { return p[i]; }
	cIGZUnknown *p[13];
};
struct cGutters3
{
	__forceinline cGutters3() { v[0] = 0; v[1] = 0; v[2] = 0; }
	uint32_t &operator[](int i) { return v[i]; }
	uint32_t v[3];
};
struct cStr20 { uint8_t d[0x14]; };
struct cVec148 { cVec148() : a(0), b(0), c(0) {} cStr20 *a, *b, *c; ~cVec148(); void Resize(uint32_t n);   /* 0x005C87A0 */ int32_t Count() const { return b - a; } };
struct cBrowserEntryC
{
	cBrowserEntryC();    // 0x009A1F0F
	uint32_t a;
	cIGZUnknown *b;
	cBrowserStringM s1;   // +0x8
	void *Destroy(uint32_t flag);   // 0x009A2E07 (the scalar deleting destructor)
};
struct cFSV2 : std::vector<std::vector<uint32_t> >
{
	void Resize1(size_t n);   // 0x009A5A8A
};
struct cU32Vec { uint32_t *s, *f, *e; uint32_t *Erase(uint32_t *it); /* 0x008D3333 */ void PushBack(const uint32_t &x); /* 0x008FF785 (framework copy of vector<uint32_t>::push_back) */ };
class cGZWinFileBrowser : public cIGZWinFileBrowser, public cGZWin
{
public:
	cGZWinFileBrowser();
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cGZMessage &msg);
	virtual bool Init();
	virtual bool Shutdown();
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);
	virtual uint32_t SetFlag(uint32_t flag, bool value);
	virtual bool GZPaint();
	virtual ~cGZWinFileBrowser();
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
	virtual bool Slot18(cGZFileBrowserSelection *a);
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
	bool ClearFilterSets();   // 0x009A35F9
	void SelectFirstDrive();   // 0x009A32AB
	bool GoToParentDirectory();   // 0x009A2BC4
	bool ActivateEntry(uint32_t index);   // 0x009A3447
	int32_t FindRowByText(cRZString *text);   // 0x009A2CCF
	bool LoadIconSlot(uint32_t index);   // 0x009A0EAD
	bool MakeButtonImage(cIGZBuffer **out);   // 0x009A0FEE
	void PaintIconPlaceholder(uint32_t index, cIGZBuffer *surf, cRZRect *rect);   // 0x0099EF11

protected:
	cPtrVec entries;                       // +0xDC
	cControls controls;                    // +0xE8 .. +0x11C
	uint8_t controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVec2 filterSets;             // +0x13C (a vector of 12-byte entries)
	cVec148 vec148;                        // +0x148
	uint32_t currentFilterSet;             // +0x154
	cList158 list158;                      // +0x158 (std::list)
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

class cIGZStringN : public cIGZUnknown
{
public:
	virtual void FromCharN(const char *text, uint32_t length) = 0;   // slot 3
};

cIGZCOM *GZCOM();   // 0x0090DDF1
struct cIGZNameLookup {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
    virtual void *Find(uint32_t id) = 0; };   // slot 7
struct cIGZSurfBlit {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
    virtual void vfn_0x30() = 0; virtual void vfn_0x34() = 0; virtual void vfn_0x38() = 0; virtual void vfn_0x3c() = 0;
    virtual void vfn_0x40() = 0; virtual void vfn_0x44() = 0; virtual void vfn_0x48() = 0; virtual void vfn_0x4c() = 0;
    virtual void vfn_0x50() = 0; virtual void vfn_0x54() = 0; virtual void vfn_0x58() = 0; virtual void vfn_0x5c() = 0;
    virtual void vfn_0x60() = 0; virtual void vfn_0x64() = 0; virtual void vfn_0x68() = 0; virtual void vfn_0x6c() = 0;
    virtual void vfn_0x70() = 0;
    virtual void BlitFrom(void *src, cRZRect *srcRect, cRZRect *dstRect, uint32_t z) = 0; };   // slot 29
cIGZNameLookup *GetNameTable();   // 0x00913C72

#pragma code_seg(".text$009A0EAD")
bool cGZWinFileBrowser::LoadIconSlot(uint32_t index)
{
	cIGZBuffer *surf = 0;
	bool result = false;
	if (!GZCOM()->GetClassObject(0xC470D325, 0x20732180, (void **)&surf))
	{
		cIGZGraphicSystem *gs = RZGetGraphicSystem();
		if (gs)
			gs->CreateBuffer(&surf);
	}
	if (surf)
	{
		if (surf->Init(0x12, 0x11, cGZBufferColorType(3)))
		{
			cIGZNameLookup *names = GetNameTable();
			cRZRect dst(0, 0, 0x12, 0x11);
			void *effect;
			if (names && (effect = names->Find(0xA8963EEA)) != 0)
			{
				cRZRect src(index * 18, 0, index * 18 + 0x12, 0x11);
				if (surf->Lock(0x8010))
				{
					reinterpret_cast<cIGZSurfBlit *>(surf)->BlitFrom(effect, &src, &dst, 0);
					surf->Unlock(0x8010);
				}
				surf->SetTransparency(MakeFillColor(0xFF, 0, 0xFF));
			}
			else
				PaintIconPlaceholder(index, surf, &dst);
			SetIconBuffer(index, reinterpret_cast<cIGZBuffer *>(surf));
			result = true;
		}
		surf->Release();
	}
	return result;
}
#pragma code_seg()
#pragma code_seg(".text$009A18F5")
bool cGZWinFileBrowser::Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex)
{
	if (filterIndex == (uint32_t)-1)
		filterIndex = currentFilterSet;
	cFSV2 &sets = reinterpret_cast<cFSV2 &>(filterSets);
	if (filterIndex < sets.size())
	{
		std::vector<uint32_t> &list = reinterpret_cast<std::vector<uint32_t> *>(filterSets.start)[filterIndex];
		if (index < list.size())
		{
			cBrowserEntryC *e = reinterpret_cast<cBrowserEntryC *>(list[index]);
			cRZString &s = reinterpret_cast<cRZString &>(e->s1);
			reinterpret_cast<cIGZStringN *>(name)->FromCharN(s.data(), s.size());
			*object = e->b;
			*value = e->a;
			return true;
		}
	}
	return false;
}

#pragma code_seg(".text$009A2E26")
bool cGZWinFileBrowser::Slot23(cIGZString *name, uint32_t filterIndex)
{
	if (filterIndex == (uint32_t)-1)
		filterIndex = currentFilterSet;
	cFSV2 &sets = reinterpret_cast<cFSV2 &>(filterSets);
	if (filterIndex < sets.size())
	{
		std::vector<uint32_t> &list = reinterpret_cast<std::vector<uint32_t> *>(filterSets.start)[filterIndex];
		uint32_t *end = &*list.end();
		for (uint32_t *it = &*list.begin(); it != end; ++it)
		{
			cBrowserEntryC *e = reinterpret_cast<cBrowserEntryC *>(*it);
			if (name->IsEqual(reinterpret_cast<cRZString *>(&e->s1), true))
			{
				if (e->b)
					e->b->Release();
				e->Destroy(1);
				reinterpret_cast<cU32Vec *>(&list)->Erase(it);
				layoutDirty = true;
				InvalidateSelfAndParents();
				return true;
			}
		}
	}
	return false;
}

#pragma code_seg(".text$009A2FCE")
bool cGZWinFileBrowser::Slot24(uint32_t value, uint32_t filterIndex)
{
	if (filterIndex == (uint32_t)-1)
		filterIndex = currentFilterSet;
	cFSV2 &sets = reinterpret_cast<cFSV2 &>(filterSets);
	if (filterIndex < sets.size())
	{
		std::vector<uint32_t> &list = reinterpret_cast<std::vector<uint32_t> *>(filterSets.start)[filterIndex];
		uint32_t *it = &*list.begin();
		uint32_t *end = &*list.end();
		for (; it != end; ++it)
		{
			cBrowserEntryC *e = reinterpret_cast<cBrowserEntryC *>(*it);
			if (e->a == value)
			{
				if (e->b)
					e->b->Release();
				e->Destroy(1);
				reinterpret_cast<cU32Vec *>(&list)->Erase(it);
				layoutDirty = true;
				InvalidateSelfAndParents();
				return true;
			}
		}
	}
	return false;
}
#pragma code_seg()
struct cBrowserEntryA2
{
	uint32_t id;
	uint32_t b, c;
	cRZString name;
};
struct cStdStrOps
{
	void *Append(const std::string *s);   // 0x00408C20
	void PushBack(char c);   // 0x00417A70
};
#pragma code_seg(".text$009A3447")
bool cGZWinFileBrowser::ActivateEntry(uint32_t index)
{
	std::vector<uint32_t> &ev = reinterpret_cast<std::vector<uint32_t> &>(entries);
	if (index < ev.size())
	{
		cBrowserEntryA2 *e = reinterpret_cast<cBrowserEntryA2 *>(entries.start[index]);
		switch (e->id)
		{
		case 0xBAA88501:
			Slot30();
			break;
		case 0xBAA88502:
			{
				cRZString path(reinterpret_cast<cRZString &>(currentDirectory), 0, (uint32_t)-1);
				reinterpret_cast<cStdStrOps *>(static_cast<std::string *>(&path))->Append(&e->name);
				reinterpret_cast<cStdStrOps *>(static_cast<std::string *>(&path))->PushBack(0x5C);
				Slot31(&path);
			}
			break;
		}
		return true;
	}
	return false;
}
#pragma code_seg()
