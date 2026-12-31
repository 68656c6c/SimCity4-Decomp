#ifndef SC4_CIGZWINFILEBROWSER_H
#define SC4_CIGZWINFILEBROWSER_H

#include "gzcom.h"

class cIGZBuffer;
class cIGZFont;
class cIGZString;
class cIGZWin;

class __declspec(novtable) cIGZWinFileBrowser : public cIGZUnknown
{
public:
	// What is selected, filled by slots 18 and 90 (0x009A00FC). The strings belong to the window. The name is the original one (Mac signature of
	// 0x009A00FC); the member names are ours.
	struct Selection
	{
		uint32_t type;           // 0: the parent directory, 1: a directory, 2: a file
		uint32_t filterValue;    // +0x04, of the filter that a file came through; else 0
		cIGZString *path;        // +0x08, directory and name
		cIGZString *directory;   // +0x0C
		cIGZString *name;        // +0x10
	};
	typedef char Selection_size[sizeof(Selection) == 0x14 ? 1 : -1];

	virtual cIGZWin *AsIGZWin() = 0;                                     // 3
	virtual void EndDialog(uint32_t code) = 0;                           // 4
	virtual void SetFlagBits(uint32_t flag) = 0;                         // 5
	virtual void SetFlagsAll(uint32_t flags) = 0;                        // 6
	virtual void ClearFlagBits(uint32_t flag) = 0;                       // 7
	virtual bool IsFlagBitSet(uint32_t flag) = 0;                        // 8
	virtual uint32_t GetFlagBits() = 0;                                  // 9
	virtual cIGZWin *GetChildControl(uint32_t id) = 0;                   // 10
	virtual void EnableChildControl(uint32_t id, bool enable) = 0;       // 11
	virtual void SetIconBuffer(uint32_t index, cIGZBuffer *buffer) = 0;      // 12
	virtual void SetButtonBuffer(uint32_t index, cIGZBuffer *buffer) = 0;    // 13
	virtual bool GetDirectoryTextA(cIGZString *out) = 0;                 // 14 (same code as 16)
	virtual bool Slot15(cIGZString *path) = 0;                           // 15 (ChangeDirectory?)
	virtual bool GetDirectoryTextB(cIGZString *out) = 0;                 // 16
	virtual bool SetCurrentDirectoryLocation(cIGZString *path) = 0;      // 17
	virtual bool Slot18(Selection *out) = 0;                                 // 18 (GetSelection in the Mac build, not certain)
	virtual bool SetSelection(cIGZString *path) = 0;                     // 19
	virtual bool Slot20(uint32_t index, cIGZString *name, cIGZUnknown **object, uint32_t *value, uint32_t filterIndex) = 0;   // 20
	virtual bool Slot21(cIGZString *name, cIGZUnknown *object, uint32_t value, uint32_t filterIndex) = 0;   // 21 (AddFilter in the Mac build, with a cIGZBuffer * as object)
	virtual bool Slot22(cIGZString *name, uint32_t filterIndex) = 0;                     // 22
	virtual bool Slot23(cIGZString *name, uint32_t filterIndex) = 0;                     // 23
	virtual bool Slot24(uint32_t value, uint32_t filterIndex) = 0;                     // 24
	virtual bool Refresh() = 0;                                          // 25
	virtual bool SetCurrentFilterSet(uint32_t index) = 0;                // 26
	virtual bool GetDefaultSelection(uint32_t *id, cIGZString *a, cIGZString *b) = 0;   // 27
	virtual bool SetDefaultSelection(uint32_t id, cIGZString *a, cIGZString *b) = 0;    // 28
	virtual bool SetNewDirectoryName(cIGZString *name) = 0;              // 29
	virtual void Slot30() = 0;                                           // 30
	virtual bool Slot31(cIGZString *path) = 0;                                 // 31
	virtual bool CreateNewDirectory() = 0;                               // 32
	virtual bool Slot33(cIGZString *path) = 0;                                 // 33
	virtual bool GetFileSort(uint32_t *column, uint32_t *direction) = 0;      // 34
	virtual bool SetFileSort(uint32_t column, uint32_t direction) = 0;        // 35
	virtual bool GetDirectorySort(uint32_t *direction) = 0;              // 36
	virtual bool SetDirectorySort(uint32_t direction) = 0;               // 37
	virtual bool GetFileListLayout3(uint32_t *a, uint32_t *b, uint32_t *c) = 0;   // 38
	virtual bool GetFileListLayout2(uint32_t *order, uint32_t *count) = 0;        // 39
	virtual bool SetFileListLayout3(uint32_t a, uint32_t b, uint32_t c) = 0;      // 40
	virtual bool SetFileListLayout2(uint32_t *order, uint32_t count) = 0;         // 41
	virtual cIGZFont *GetNameFieldFont() = 0;                            // 42
	virtual uint32_t GetNameFieldColors(int32_t index) = 0;              // 43
	virtual int32_t GetNameFieldAlignment() = 0;                         // 44
	virtual bool SetNameFieldFont(cIGZFont *font) = 0;                   // 45
	virtual bool SetNameFieldColors(int32_t index, uint32_t color) = 0;  // 46
	virtual bool SetNameFieldAlignment(int8_t alignment) = 0;            // 47
	virtual cIGZFont *GetTypeFieldFont() = 0;                            // 48
	virtual uint32_t GetTypeFieldColors(int32_t index) = 0;              // 49
	virtual int32_t GetTypeFieldAlignment() = 0;                         // 50
	virtual bool SetTypeFieldFont(cIGZFont *font) = 0;                   // 51
	virtual bool SetTypeFieldColors(int32_t index, uint32_t color) = 0;  // 52
	virtual bool SetTypeFieldAlignment(int8_t alignment) = 0;            // 53
	virtual cIGZFont *GetDriveFieldFont() = 0;                           // 54
	virtual uint32_t GetDriveFieldColors(int32_t index) = 0;             // 55
	virtual int32_t GetDriveFieldAlignment() = 0;                        // 56
	virtual bool SetDriveFieldFont(cIGZFont *font) = 0;                  // 57
	virtual bool SetDriveFieldColors(int32_t index, uint32_t color) = 0; // 58
	virtual bool SetDriveFieldAlignment(int8_t alignment) = 0;           // 59
	virtual uint32_t GetIconColumnWidth() = 0;                           // 60
	virtual bool SetIconColumnWidth(uint32_t width) = 0;                 // 61
	virtual uint32_t GetTypeColumnWidth() = 0;                           // 62
	virtual bool SetTypeColumnWidth(uint32_t width) = 0;                 // 63
	virtual uint32_t GetRowHeight() = 0;                                 // 64
	virtual bool SetRowHeight(uint32_t height) = 0;                      // 65
	virtual bool GetLineGrid(bool *enabled, uint32_t *color) = 0;        // 66
	virtual bool SetLineGrid(bool enabled, uint32_t color) = 0;          // 67
	virtual bool GetColumnGrid(bool *enabled, uint32_t *color) = 0;      // 68
	virtual bool SetColumnGrid(bool enabled, uint32_t color) = 0;        // 69
	virtual bool GetHighlightColor(uint32_t *a, uint32_t *b) = 0;        // 70
	virtual bool SetHighlightColor(uint32_t a, uint32_t b) = 0;          // 71
	virtual bool GetGutters(uint32_t *a, uint32_t *b, uint32_t *c) = 0;  // 72
	virtual bool SetGutters(uint32_t a, uint32_t b, uint32_t c) = 0;     // 73
	virtual cIGZFont *GetDefaultFont() = 0;                              // 74
	virtual bool SetDefaultFont(cIGZFont *font) = 0;                     // 75
	virtual bool GetParentDirectoryText(cIGZString *out) = 0;            // 76
	virtual bool SetParentDirectoryText(cIGZString *text) = 0;           // 77
	virtual bool GetOutlineUse() = 0;                                    // 78
	virtual bool SetOutlineUse(bool use) = 0;                            // 79
	virtual uint32_t GetDriveListSize() = 0;                             // 80
	virtual bool SetDriveListSize(uint32_t size) = 0;                    // 81
	virtual uint32_t GetBackgroundColor() = 0;                           // 82
	virtual bool SetBackgroundColor(uint32_t color) = 0;                 // 83
	virtual cIGZBuffer *GetBackgroundImage() = 0;                        // 84
	virtual bool SetBackgroundImage(cIGZBuffer *image) = 0;              // 85
	virtual bool GetBackgroundTransparent() = 0;                         // 86
	virtual void SetBackgroundTransparent(bool transparent) = 0;         // 87
	virtual bool Slot88() = 0;                                           // 88 (thunk to GZPaint)
	virtual void FinalRelease() = 0;                                     // 89
	virtual bool GetSelectionInternal(Selection *out) = 0; // 90
	virtual bool Slot91() = 0;                                           // 91
	virtual void Slot92() = 0;                                           // 92
	virtual bool Slot93() = 0;                                           // 93
	virtual void Slot94() = 0;                                           // 94
	virtual bool Slot95() = 0;                                           // 95
	virtual bool UpdateFileList() = 0;                                   // 96
	virtual bool UpdateDirectoryList() = 0;                              // 97
	virtual bool PullDriveListDown() = 0;                                // 98
	virtual bool Slot99() = 0;                                           // 99
	virtual bool Slot100(uint32_t a) = 0;                                // 100
	virtual bool Slot101(uint32_t a) = 0;                                // 101
	virtual bool Slot102(uint32_t a) = 0;                                // 102 (selects an entry of the file list)
	virtual bool Slot103(uint32_t a) = 0;                                // 103
	virtual bool Slot104() = 0;                                          // 104 (deletes the entries of the file list)
	virtual bool Slot105() = 0;                                          // 105
	virtual bool LayoutControls() = 0;                                   // 106
};

#endif
