#ifndef SC4_CGZWINFILEBROWSER_H
#define SC4_CGZWINFILEBROWSER_H

#include "cFileBrowserField.h"
#include "cFileListColumn.h"
#include "cFilterSetVector.h"
#include "cGZWin.h"
#include "cIGZWinFileBrowser.h"
#include "cRZString.h"

struct cGZFileBrowserSelection;
class cIGZBuffer;
class cIGZFont;
class cIGZWinBtn;

class cGZWinFileBrowser : public cIGZWinFileBrowser, public cGZWin
{
public:
	bool ClearFilterSets();   // 0x009A35F9
	void SelectFirstDrive();   // 0x009A32AB
	bool GoToParentDirectory();   // 0x009A2BC4
	bool ActivateEntry(uint32_t index);   // 0x009A3447
	int32_t FindRowByText(cRZString *text);   // 0x009A2CCF
	bool LoadIconSlot(uint32_t index);   // 0x009A0EAD
	bool CreateDefaultImage(uint32_t index, cIGZUnknown **out);   // 0x009A1163
	bool MakeButtonImage(cIGZBuffer **out);   // 0x009A0FEE
	void PaintIconPlaceholder(uint32_t index, cIGZBuffer *surf, cRZRect *rect);   // 0x0099EF11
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
	virtual bool Slot20(uint32_t a, cIGZString *b, cIGZUnknown **c, uint32_t *d, uint32_t e);
	virtual bool Slot21(cIGZString *a, cIGZUnknown *b, uint32_t c, uint32_t d);
	virtual bool Slot22(cIGZString *a, uint32_t b);
	virtual bool Slot23(cIGZString *a, uint32_t b);
	virtual bool Slot24(uint32_t a, uint32_t b);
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

protected:
	uint32_t *listStart;                   // +0xDC (start, finish, end of a vector freed with RZSTLFree)
	uint32_t *listFinish;                  // +0xE0
	uint32_t *listEnd;                     // +0xE4
	cIGZUnknown *controlE8[3];             // +0xE8
	cIGZWinBtn * buttonF4;   // +0xF4
	cIGZWinBtn * buttonF8;   // +0xF8
	cIGZUnknown *controlFC[3];             // +0xFC
	cIGZWinBtn * button108;  // +0x108
	cIGZWinBtn * button10C;  // +0x10C
	cIGZUnknown *control110[3];            // +0x110
	bool controlEnabled[13];            // +0x11C
	uint8_t pad129[3];
	uint32_t fileSortColumn;               // +0x12C
	uint32_t fileSortDirection;            // +0x130
	uint32_t directorySort;                // +0x134
	void *compareFn;                       // +0x138
	cFilterSetVector filterSets;           // +0x13C (a vector of 12-byte entries)
	uint32_t vec148[3];                    // +0x148
	uint32_t currentFilterSet;             // +0x154
	uint32_t list158;                      // +0x158 (std::list)
	uint8_t byte15C;                       // +0x15C
	uint8_t pad15D[3];
	uint32_t dialogFlags;                  // +0x160
	uint32_t gutters[3];                   // +0x164
	cRZString currentDirectory;            // +0x170
	cRZString string184;                   // +0x184
	uint32_t selectionId;                  // +0x198
	uint32_t unknown19C;                   // +0x19C
	cRZString defaultSelection;            // +0x1A0
	cRZString parentDirectoryText;         // +0x1B4
	cRZString newDirectoryName;            // +0x1C8
	cFileListColumn columns[6];            // +0x1DC
	uint32_t rowHeight;                    // +0x224
	uint32_t columnCount;                  // +0x228
	uint32_t unknown22C;                   // +0x22C
	uint32_t driveListSize;                // +0x230
	uint32_t unknown234;                   // +0x234
	cFileBrowserField fields[4];           // +0x238 (name, type, ?, drive)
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
	uint32_t object320[2];                 // +0x320
	cRZString selection328;                // +0x328
	cRZString selection33C;                // +0x33C
	cRZString selection350;                // +0x350
};

#endif
