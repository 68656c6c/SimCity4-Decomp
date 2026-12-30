#ifndef SC4_CGZWINGRID_H
#define SC4_CGZWINGRID_H
// cGZWinGrid: the framework's scrollable table of cells, also used as a list box (constructor 0x009ABC95, 0x2E8 bytes), and its
// interface cIGZWinGrid (IID 0xDAA6B9BE, 140 slots). The interface is the first base (vtable 0x00ADD578, 142 slots), cGZWin the
// second at +4 (vtable 0x00ADD7B0, 151 slots), so the overrides of cGZWin get `this` at +4.
// Layout: the constructor and the destructor (0x009ABF83) build and destroy every member at the offset given here; the size is that of
// the ten `new` in the program (for example 0x005F9FBE).
// Slots: names and argument types come from the Mac build (work/gx/classtables); every method pops the bytes of the arguments declared here
// (slot 129 jumps on to QueryInterface). The Mac build has enums where this header has uint32_t for the
// flags and int32_t for selection rules, hit results, cell types and sort orders. Parameter names are ours. No slot name
// is overloaded, so the order of declaration is the order of the slots.
// Members with an address are functions of the program; their names come from the Mac build too (work/gx/winmac.tsv, some with few votes),
// but those marked "our name" have no known original name.
#include <stddef.h>
#include <list>
#include <map>
#include <set>
#include "gzcom.h"
#include "cGZWin.h"
#include "cRZRect.h"
#include "cRZString.h"

class cIGZBuffer;
class cIGZDrawContext;
class cIGZFont;
class cIGZMessageTarget;

// a stop watch (0x18 bytes)
class cRZTimer
{
public:
	cRZTimer(int32_t units);   // 0x0088FEDF
	~cRZTimer();               // 0x00A6D837
	bool IsTimerRunning();     // 0x0088FEFB
	uint32_t GetElapsedTime(); // 0x00890198
	void Reset();              // 0x0088FF0A
	void Restart();            // 0x0089058F

	int32_t units;
	uint32_t unknown_0x04[5];
};

// a table of which only the used cells are stored: the rows by number, in each the cells by column (0x24 bytes)
template <class T> class cRZSparseMatrix
{
public:
	struct Cell
	{
		int32_t column;
		T value;
	};
	struct Row
	{
		int32_t row;
		std::map<int32_t, Cell> cells;
	};
	typedef std::map<int32_t, Row> RowMap;
	struct UserCell
	{
		int32_t column;
		int32_t row;
		T value;
	};
	// walks the used cells of one column
	struct ColIterator
	{
		bool operator==(const ColIterator &other) const;   // 0x009A7577
		ColIterator &operator++();                         // 0x009A8FEC

		cRZSparseMatrix *matrix;
		void *row;    // the node of the row map
		Cell *cell;   // 0 at the end
	};

	cRZSparseMatrix();                          // 0x009ABB63
	~cRZSparseMatrix() { Reset(); }             // in 0x009ABF83
	bool Reset();                               // 0x009AB9AB, for pointers 0x009AB9C5; our name
	bool GetCellPtr(int32_t column, int32_t row, T **out);                 // 0x009A9BD7
	bool InsertCell(int32_t column, int32_t row, T *value, T *old);        // 0x009AC02F, for pointers 0x009AC157
	bool RemoveCell(int32_t column, int32_t row, T *old);                  // 0x009AB6B4
	int32_t GetCellRange(int32_t firstColumn, int32_t lastColumn, int32_t firstRow, int32_t lastRow, UserCell *cells);   // 0x009A92DB
	int32_t GetMinUsedCol(int32_t &row);                                   // 0x009A91D4
	int32_t GetMinUsedRow(int32_t &column);                                // 0x009A917D
	int32_t GetMaxUsedCol(int32_t &row);                                   // 0x009A9225
	int32_t GetMaxUsedRow(int32_t &column);                                // 0x009A91A6
	int32_t GetColCountForRow(int32_t row);                                // 0x009A9B7D
	int32_t GetRowCountForCol(int32_t column);                             // 0x009A9B9E
	ColIterator FindCol(int32_t column);                                   // 0x009A9122, our name
	bool GetMinMaxUsedColForRow(int32_t row, int32_t &first, int32_t &last);      // 0x009A9A89
	bool GetMinMaxUsedRowForCol(int32_t column, int32_t &first, int32_t &last);   // 0x009A9ADA

	RowMap rows;
	int32_t cellCount;
	int32_t rowMin;
	int32_t rowMax;
	int32_t columnMin;
	int32_t columnMax;
	bool fixed;
};

class cIGZWinGrid : public cIGZUnknown
{
public:
	struct CellCoordinates
	{
		int32_t column;
		int32_t row;
	};

	// how a cell or a heading looks
	struct CellFormat
	{
		CellFormat();   // 0x009A5BF2

		cIGZFont *font;
		uint32_t colors[6];          // +0x04, text and background: of an enabled cell, a disabled one, a selected one
		uint8_t wrap;                // +0x1C
		uint8_t alignment;           // +0x1D, 3: centre, 4: right (0x009A5FE3)
		uint8_t verticalAlignment;   // +0x1E, 6: centre (0x009A5FE3)
		uint8_t border;              // +0x1F
		int32_t borderWidth;         // +0x20
	};

	// the format of a column or a row, with its size (-1: not set)
	struct CellFormatExtra : public CellFormat
	{
		CellFormatExtra();                           // 0x009A5C36
		CellFormatExtra(const CellFormat &format);   // 0x009A5C4A

		int16_t size;               // +0x24
		int16_t sizeCachedActual;   // +0x26
	};

	// what a cell holds (0x1C bytes)
	struct CellData
	{
		int32_t type;
		int32_t column;
		int32_t row;
		void *value;               // +0x0C, by type: a cRZString, a cIGZBuffer, a cIGZWin
		CellFormat *format;        // +0x10
		cIGZUnknown *extraData;    // +0x14
		int32_t flags;             // +0x18

		bool operator<(const CellData &other) const { return value < other.value; }   // the order of cGZWinGrid::windowCells (0x009A93A1)
	};

	// all that is needed to draw a cell; also goes to the window that draws the cells itself
	struct OwnerDrawInfo
	{
		cIGZWinGrid *grid;
		int32_t column;
		int32_t row;
		cRZRect *rect;            // +0x0C
		cRZRect *clip;            // +0x10
		cRZRect *bounds;          // +0x14
		cIGZBuffer *buffer;       // +0x18
		cIGZDrawContext *draw;    // +0x1C
		CellFormat *format;       // +0x20
		CellData *data;           // +0x24
		bool selected;            // +0x28
		bool enabled;             // +0x29
	};

	typedef int (*SortCallback)(const CellData *a, const CellData *b);

	virtual bool Init() = 0;   // slot 3
	virtual bool Shutdown() = 0;
	virtual cIGZWin *AsIGZWin() = 0;
	virtual bool Refresh() = 0;
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual bool GetGridArea(cRZRect &area) = 0;
	virtual bool GetCellArea(cRZRect &area) = 0;
	virtual void SetFlag(uint32_t flag) = 0;   // slot 10
	virtual void SetFlags(uint32_t flags) = 0;
	virtual void ClearFlag(uint32_t flag) = 0;
	virtual bool IsFlagSet(uint32_t flag) = 0;
	virtual uint32_t GetFlags() = 0;
	virtual void SetDefaultFont(cIGZFont *font) = 0;
	virtual cIGZFont *GetDefaultFont() = 0;
	virtual bool SetDefaultFontColor(uint32_t color, int32_t index) = 0;
	virtual bool GetDefaultFontColor(uint32_t &color, int32_t index) = 0;
	virtual bool SetDefaultFontColorByColumns(uint32_t color, int32_t index, int32_t first, int32_t count) = 0;
	virtual bool SetDefaultFontColorByRows(uint32_t color, int32_t index, int32_t first, int32_t count) = 0;   // slot 20
	virtual bool SetDefaultTextWrapping(bool wrap) = 0;
	virtual bool GetDefaultTextWrapping() = 0;
	virtual bool GetGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom) = 0;
	virtual bool SetGutters(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual bool GetCellGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom) = 0;
	virtual bool SetCellGutters(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual void SetOutlineUse(bool use, uint32_t color) = 0;
	virtual uint32_t GetOutlineColor() = 0;
	virtual int32_t PauseRecalculations(bool pause) = 0;
	virtual bool ActLikeAListbox(int32_t columns, int32_t maxCount, bool flag) = 0;   // slot 30
	virtual bool ScrollCellsVertically(int32_t rows) = 0;
	virtual bool ScrollCellsHorizontally(int32_t columns) = 0;
	virtual bool ScrollPagesVertically(int32_t pages) = 0;
	virtual bool ScrollPagesHorizontally(int32_t pages) = 0;
	virtual bool ScrollToColumn(int32_t column) = 0;
	virtual bool ScrollToRow(int32_t row) = 0;
	virtual bool ScrollToCell(int32_t column, int32_t row) = 0;
	virtual bool GetSelectionRules(int32_t &rule, int32_t &maxCount) = 0;
	virtual bool SetSelectionRules(int32_t rule, int32_t maxCount) = 0;
	virtual uint32_t GetSelectionCount() = 0;   // slot 40
	virtual bool GetSelections(CellCoordinates *cells, int32_t &count) = 0;
	virtual bool GetSelection(int32_t &column, int32_t &row) = 0;
	virtual bool SetSelection(int32_t column, int32_t row) = 0;
	virtual bool AddCellToSelection(int32_t column, int32_t row, bool select) = 0;
	virtual bool GetCellIsSelected(int32_t column, int32_t row) = 0;
	virtual bool ClearSelection() = 0;
	virtual bool EnableFixedRanges(bool columns, bool rows) = 0;
	virtual bool SetCellLimits(int32_t columns, int32_t rows) = 0;
	virtual bool GetCellLimits(int32_t &columns, int32_t &rows) = 0;
	virtual bool GetCellUsedRange(cRZRect &range) = 0;   // slot 50
	virtual bool GetCellVisibleRange(cRZRect &range) = 0;
	virtual bool IsColumnWithinBounds(int32_t column) = 0;
	virtual bool IsRowWithinBounds(int32_t row) = 0;
	virtual bool IsCellWithinBounds(int32_t column, int32_t row) = 0;
	virtual bool GetMostRecentlyAddedCell(int32_t &column, int32_t &row) = 0;
	virtual bool SetBackgroundColor(uint32_t color) = 0;
	virtual bool SetBackgroundBitmap(cIGZBuffer *bitmap) = 0;
	virtual bool SetGridColors(int32_t a, int32_t b) = 0;
	virtual void GetGridColors(int32_t &a, int32_t &b) = 0;
	virtual bool SetDefaultTextAlignment(int32_t alignment) = 0;   // slot 60
	virtual bool SetDefaultTextAlignmentByColumns(int32_t first, int32_t count, int32_t alignment) = 0;
	virtual bool SetDefaultTextAlignmentByRows(int32_t first, int32_t count, int32_t alignment) = 0;
	virtual int32_t GetDefaultTextAlignment() = 0;
	virtual void SetDefaultColumnWidth(int32_t width) = 0;
	virtual bool SetColumnWidth(int32_t first, int32_t count, int32_t width) = 0;
	virtual void SetDefaultRowHeight(int32_t height) = 0;
	virtual bool SetRowHeight(int32_t first, int32_t count, int32_t height) = 0;
	virtual int32_t GetDefaultColumnWidth() = 0;
	virtual int32_t GetDefaultRowHeight() = 0;
	virtual int32_t GetColumnWidth(int32_t first, int32_t count) = 0;   // slot 70
	virtual int32_t GetRowHeight(int32_t first, int32_t count) = 0;
	virtual bool GetColumnHeaderArea(int32_t column, cRZRect &area) = 0;
	virtual bool GetRowHeaderArea(int32_t row, cRZRect &area) = 0;
	virtual void EnableHeaders(bool columns, bool rows) = 0;
	virtual bool GetHeaderSizes(int32_t &a, int32_t &b) = 0;
	virtual bool SetHeaderSizes(int32_t a, int32_t b) = 0;
	virtual bool SetHeadingFormat(const CellFormat &format) = 0;
	virtual bool GetColumnHeading(int32_t column, cIGZString &text) = 0;
	virtual bool SetColumnHeading(int32_t column, const cIGZString &text) = 0;
	virtual bool GetRowHeading(int32_t row, cIGZString &text) = 0;   // slot 80
	virtual bool SetRowHeading(int32_t row, const cIGZString &text) = 0;
	virtual bool ClearAllRowHeadings() = 0;
	virtual bool ClearAllColumnHeadings() = 0;
	virtual bool GetCellFormat(int32_t column, int32_t row, CellFormat &format) = 0;
	virtual bool SetCellFormat(int32_t column, int32_t row, const CellFormat &format) = 0;
	virtual bool ClearCellFormat(int32_t column, int32_t row) = 0;
	virtual bool GetColCellFormatExtra(int32_t column, CellFormatExtra **format) = 0;
	virtual bool GetRowCellFormatExtra(int32_t row, CellFormatExtra **format) = 0;
	virtual bool GetColRowCellFormatExtra(int32_t column, int32_t row, CellFormatExtra **format) = 0;
	virtual bool SetCellFont(int32_t column, int32_t row, cIGZFont *font) = 0;   // slot 90
	virtual bool SetCellColors(int32_t column, int32_t row, int32_t index, uint32_t color) = 0;
	virtual bool SetCellWrapping(int32_t column, int32_t row, int32_t wrap) = 0;
	virtual bool SetCellAlignment(int32_t column, int32_t row, int32_t a, int32_t b) = 0;
	virtual bool SetCellBorder(int32_t column, int32_t row, int32_t border, int32_t width) = 0;
	virtual bool GetCellType(int32_t column, int32_t row, int32_t &type) = 0;
	virtual bool ClearCell(int32_t column, int32_t row) = 0;
	virtual bool ClearCellRect(int32_t column, int32_t row, int32_t columnCount, int32_t rowCount) = 0;
	virtual bool ClearAllCells() = 0;
	virtual bool DeleteCell(int32_t a, int32_t b, int32_t c, int32_t d) = 0;
	virtual bool DeleteColumns(int32_t first, int32_t count, int32_t mode) = 0;   // slot 100
	virtual bool DeleteRows(int32_t first, int32_t count, int32_t mode) = 0;
	virtual bool CopyColumns(int32_t a, int32_t b, int32_t c, bool d) = 0;
	virtual bool CopyRows(int32_t a, int32_t b, int32_t c, bool d) = 0;
	virtual bool IsCellVisible(int32_t column, int32_t row) = 0;
	virtual bool MakeCellVisible(int32_t column, int32_t row) = 0;
	virtual bool GetCellRect(int32_t column, int32_t row, cRZRect &rect) = 0;
	virtual bool GetFirstVisibleCell(int32_t &column, int32_t &row) = 0;
	virtual bool SetFirstVisibleCell(int32_t column, int32_t row) = 0;
	virtual bool GetVisibleColumnAndRowCount(float &columns, float &rows) = 0;
	virtual bool DoCursorHitTest(int32_t x, int32_t y, int32_t &result, CellCoordinates &cell) = 0;   // slot 110
	virtual bool GetCellTextValue(int32_t column, int32_t row, cIGZString &text) = 0;
	virtual bool SetCellTextValue(int32_t column, int32_t row, const char *text, uint32_t length, int32_t mode, bool flag) = 0;
	virtual bool GetCellBitmap(int32_t column, int32_t row, cIGZBuffer **bitmap) = 0;
	virtual bool SetCellBitmap(int32_t column, int32_t row, cIGZBuffer *bitmap, int32_t mode) = 0;
	virtual bool GetCellWindow(int32_t column, int32_t row, cIGZWin **win) = 0;
	virtual bool SetCellWindow(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH, int32_t mode) = 0;
	virtual bool IsWindowACellWindow(cIGZWin *win, uint32_t id, int32_t *column, int32_t *row) = 0;
	virtual void ResizeColumnToFitCellWindows(int32_t first, int32_t count) = 0;
	virtual bool SetCellExtraData(int32_t column, int32_t row, void *data) = 0;
	virtual void *GetCellExtraData(int32_t column, int32_t row) = 0;   // slot 120
	virtual bool SetColumnExtraData(int32_t column, void *data) = 0;
	virtual void *GetColumnExtraData(int32_t column) = 0;
	virtual bool SetRowExtraData(int32_t row, void *data) = 0;
	virtual void *GetRowExtraData(int32_t row) = 0;
	virtual bool SetExtraData(void *data) = 0;
	virtual void *GetExtraData() = 0;
	virtual bool GetCellExtraDataObject(int32_t column, int32_t row, uint32_t iid, void **outPtr) = 0;
	virtual bool SetCellExtraDataObject(int32_t column, int32_t row, cIGZUnknown *object) = 0;
	virtual bool GetExtraDataObject(uint32_t iid, void **outPtr) = 0;
	virtual bool SetExtraDataObject(cIGZUnknown *object) = 0;   // slot 130
	virtual void SortColumn(int32_t column, int32_t order, bool flag, SortCallback compare) = 0;
	virtual void SortRow(int32_t row, int32_t order, bool flag, SortCallback compare) = 0;
	virtual bool FindCellText(const char *text, uint32_t length, int32_t firstColumn, int32_t columnCount, int32_t firstRow, int32_t rowCount, int32_t &column, int32_t &row, bool exact) = 0;
	virtual bool SetOwnerDrawNotification(cIGZMessageTarget *target) = 0;
	virtual bool GetBufferToDrawTo(cIGZBuffer **buffer, cRZRect &area) = 0;
	virtual bool SetScrollBarImageVertical(cIGZBuffer *image, const cRZRect &area) = 0;
	virtual bool SetScrollBarImageHorizontal(cIGZBuffer *image, const cRZRect &area) = 0;
	virtual bool SetSoundID(int32_t index, int32_t soundID) = 0;
	virtual bool MakeDropDown() = 0;
};

class cGZWinGrid : public cIGZWinGrid, public cGZWin
{
public:
	cGZWinGrid(uint32_t flags);   // 0x009ABC95

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009A5CB5
	virtual uint32_t AddRef();    // 0x0094D34F
	virtual uint32_t Release();   // 0x009A7650

	virtual bool Init();   // 0x009AF121
	virtual bool Shutdown();   // 0x009ABED4
	virtual cIGZWin *AsIGZWin();   // 0x009CFA36
	virtual bool Refresh();   // 0x009AFCCB
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009A619F
	virtual bool GetGridArea(cRZRect &area);   // 0x009A76DA
	virtual bool GetCellArea(cRZRect &area);   // 0x009A7734
	virtual void SetFlag(uint32_t flag);   // 0x009A6284
	virtual void SetFlags(uint32_t flags);   // 0x009A81BE
	virtual void ClearFlag(uint32_t flag);   // 0x009A629F
	virtual bool IsFlagSet(uint32_t flag);   // 0x009A62BC
	virtual uint32_t GetFlags();   // 0x009683E0
	virtual void SetDefaultFont(cIGZFont *font);   // 0x009A62F0
	virtual cIGZFont *GetDefaultFont();   // 0x009A6333
	virtual bool SetDefaultFontColor(uint32_t color, int32_t index);   // 0x009A633A
	virtual bool GetDefaultFontColor(uint32_t &color, int32_t index);   // 0x009A6357
	virtual bool SetDefaultFontColorByColumns(uint32_t color, int32_t index, int32_t first, int32_t count);   // 0x009AC269
	virtual bool SetDefaultFontColorByRows(uint32_t color, int32_t index, int32_t first, int32_t count);   // 0x009AC2E9
	virtual bool SetDefaultTextWrapping(bool wrap);   // 0x009A6376
	virtual bool GetDefaultTextWrapping();   // 0x009A63B4
	virtual bool GetGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom);   // 0x009A63BF
	virtual bool SetGutters(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009A63F4
	virtual bool GetCellGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom);   // 0x009A642D
	virtual bool SetCellGutters(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009A6462
	virtual void SetOutlineUse(bool use, uint32_t color);   // 0x009A648F
	virtual uint32_t GetOutlineColor();   // 0x0076B620
	virtual int32_t PauseRecalculations(bool pause);   // 0x009A64B3
	virtual bool ActLikeAListbox(int32_t columns, int32_t maxCount, bool flag);   // 0x009AA3E1
	virtual bool ScrollCellsVertically(int32_t rows);   // 0x009AE48F
	virtual bool ScrollCellsHorizontally(int32_t columns);   // 0x009AD817
	virtual bool ScrollPagesVertically(int32_t pages);   // 0x009A64CB
	virtual bool ScrollPagesHorizontally(int32_t pages);   // 0x009A64DB
	virtual bool ScrollToColumn(int32_t column);   // 0x009A64EE
	virtual bool ScrollToRow(int32_t row);   // 0x009A6563
	virtual bool ScrollToCell(int32_t column, int32_t row);   // 0x009A65D8
	virtual bool GetSelectionRules(int32_t &rule, int32_t &maxCount);   // 0x009A65FB
	virtual bool SetSelectionRules(int32_t rule, int32_t maxCount);   // 0x009A6618
	virtual uint32_t GetSelectionCount();   // 0x009A96FD
	virtual bool GetSelections(CellCoordinates *cells, int32_t &count);   // 0x009A9711
	virtual bool GetSelection(int32_t &column, int32_t &row);   // 0x009A87DC
	virtual bool SetSelection(int32_t column, int32_t row);   // 0x009A9765
	virtual bool AddCellToSelection(int32_t column, int32_t row, bool select);   // 0x009AA477
	virtual bool GetCellIsSelected(int32_t column, int32_t row);   // 0x009A8809
	virtual bool ClearSelection();   // 0x009A8869
	virtual bool EnableFixedRanges(bool columns, bool rows);   // 0x009A6639
	virtual bool SetCellLimits(int32_t columns, int32_t rows);   // 0x009A667E
	virtual bool GetCellLimits(int32_t &columns, int32_t &rows);   // 0x009A6697
	virtual bool GetCellUsedRange(cRZRect &range);   // 0x009A97CE
	virtual bool GetCellVisibleRange(cRZRect &range);   // 0x009A66B4
	virtual bool IsColumnWithinBounds(int32_t column);   // 0x009A66FC
	virtual bool IsRowWithinBounds(int32_t row);   // 0x009A6722
	virtual bool IsCellWithinBounds(int32_t column, int32_t row);   // 0x009A6748
	virtual bool GetMostRecentlyAddedCell(int32_t &column, int32_t &row);   // 0x009A6778
	virtual bool SetBackgroundColor(uint32_t color);   // 0x009A679D
	virtual bool SetBackgroundBitmap(cIGZBuffer *bitmap);   // 0x009A67B1
	virtual bool SetGridColors(int32_t a, int32_t b);   // 0x009A67DE
	virtual void GetGridColors(int32_t &a, int32_t &b);   // 0x005F8AC0
	virtual bool SetDefaultTextAlignment(int32_t alignment);   // 0x009A6814
	virtual bool SetDefaultTextAlignmentByColumns(int32_t first, int32_t count, int32_t alignment);   // 0x009AC369
	virtual bool SetDefaultTextAlignmentByRows(int32_t first, int32_t count, int32_t alignment);   // 0x009AC3D2
	virtual int32_t GetDefaultTextAlignment();   // 0x00423850
	virtual void SetDefaultColumnWidth(int32_t width);   // 0x009A6823
	virtual bool SetColumnWidth(int32_t first, int32_t count, int32_t width);   // 0x009AC43B
	virtual void SetDefaultRowHeight(int32_t height);   // 0x009A6830
	virtual bool SetRowHeight(int32_t first, int32_t count, int32_t height);   // 0x009AC4AA
	virtual int32_t GetDefaultColumnWidth();   // 0x00459870
	virtual int32_t GetDefaultRowHeight();   // 0x00472E70
	virtual int32_t GetColumnWidth(int32_t first, int32_t count);   // 0x009AE35C
	virtual int32_t GetRowHeight(int32_t first, int32_t count);   // 0x009AF0F6
	virtual bool GetColumnHeaderArea(int32_t column, cRZRect &area);   // 0x009A683D
	virtual bool GetRowHeaderArea(int32_t row, cRZRect &area);   // 0x009A68E2
	virtual void EnableHeaders(bool columns, bool rows);   // 0x009A6986
	virtual bool GetHeaderSizes(int32_t &a, int32_t &b);   // 0x009A69B7
	virtual bool SetHeaderSizes(int32_t a, int32_t b);   // 0x009A69D4
	virtual bool SetHeadingFormat(const CellFormat &format);   // 0x009A69F9
	virtual bool GetColumnHeading(int32_t column, cIGZString &text);   // 0x009AD986
	virtual bool SetColumnHeading(int32_t column, const cIGZString &text);   // 0x009AD9B3
	virtual bool GetRowHeading(int32_t row, cIGZString &text);   // 0x009AD931
	virtual bool SetRowHeading(int32_t row, const cIGZString &text);   // 0x009AD95E
	virtual bool ClearAllRowHeadings();   // 0x009AB87B
	virtual bool ClearAllColumnHeadings();   // 0x009AB889
	virtual bool GetCellFormat(int32_t column, int32_t row, CellFormat &format);   // 0x009AA5CE
	virtual bool SetCellFormat(int32_t column, int32_t row, const CellFormat &format);   // 0x009AC519
	virtual bool ClearCellFormat(int32_t column, int32_t row);   // 0x009AB8FE
	virtual bool GetColCellFormatExtra(int32_t column, CellFormatExtra **format);   // 0x009AA7E3
	virtual bool GetRowCellFormatExtra(int32_t row, CellFormatExtra **format);   // 0x009AA7FB
	virtual bool GetColRowCellFormatExtra(int32_t column, int32_t row, CellFormatExtra **format);   // 0x009A6C14
	virtual bool SetCellFont(int32_t column, int32_t row, cIGZFont *font);   // 0x009AC741
	virtual bool SetCellColors(int32_t column, int32_t row, int32_t index, uint32_t color);   // 0x009AC866
	virtual bool SetCellWrapping(int32_t column, int32_t row, int32_t wrap);   // 0x009AC960
	virtual bool SetCellAlignment(int32_t column, int32_t row, int32_t a, int32_t b);   // 0x009ACA52
	virtual bool SetCellBorder(int32_t column, int32_t row, int32_t border, int32_t width);   // 0x009ACB56
	virtual bool GetCellType(int32_t column, int32_t row, int32_t &type);   // 0x009AA59C
	virtual bool ClearCell(int32_t column, int32_t row);   // 0x009AB897
	virtual bool ClearCellRect(int32_t column, int32_t row, int32_t columnCount, int32_t rowCount);   // 0x009A6A39
	virtual bool ClearAllCells();   // 0x009A6AF1
	virtual bool DeleteCell(int32_t a, int32_t b, int32_t c, int32_t d);   // 0x00938789
	virtual bool DeleteColumns(int32_t first, int32_t count, int32_t mode);   // 0x009AE5AC
	virtual bool DeleteRows(int32_t first, int32_t count, int32_t mode);   // 0x009AE6DF
	virtual bool CopyColumns(int32_t a, int32_t b, int32_t c, bool d);   // 0x009AD9DB
	virtual bool CopyRows(int32_t a, int32_t b, int32_t c, bool d);   // 0x009ADB72
	virtual bool IsCellVisible(int32_t column, int32_t row);   // 0x009A6B50
	virtual bool MakeCellVisible(int32_t column, int32_t row);   // 0x009AFC65
	virtual bool GetCellRect(int32_t column, int32_t row, cRZRect &rect);   // 0x009AE813
	virtual bool GetFirstVisibleCell(int32_t &column, int32_t &row);   // 0x009A6BA5
	virtual bool SetFirstVisibleCell(int32_t column, int32_t row);   // 0x009A6BC2
	virtual bool GetVisibleColumnAndRowCount(float &columns, float &rows);   // 0x009A6BF7
	virtual bool DoCursorHitTest(int32_t x, int32_t y, int32_t &result, CellCoordinates &cell);   // 0x009A7C69
	virtual bool GetCellTextValue(int32_t column, int32_t row, cIGZString &text);   // 0x009AA813
	virtual bool SetCellTextValue(int32_t column, int32_t row, const char *text, uint32_t length, int32_t mode, bool flag);   // 0x009AE8CB
	virtual bool GetCellBitmap(int32_t column, int32_t row, cIGZBuffer **bitmap);   // 0x009AA8AA
	virtual bool SetCellBitmap(int32_t column, int32_t row, cIGZBuffer *bitmap, int32_t mode);   // 0x009AEB66
	virtual bool GetCellWindow(int32_t column, int32_t row, cIGZWin **win);   // 0x009AA8E2
	virtual bool SetCellWindow(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH, int32_t mode);   // 0x009AECB7
	virtual bool IsWindowACellWindow(cIGZWin *win, uint32_t id, int32_t *column, int32_t *row);   // 0x009A8F16
	virtual void ResizeColumnToFitCellWindows(int32_t first, int32_t count);   // 0x009ADD09
	virtual bool SetCellExtraData(int32_t column, int32_t row, void *data);   // 0x009ACE2F
	virtual void *GetCellExtraData(int32_t column, int32_t row);   // 0x009AAAD1
	virtual bool SetColumnExtraData(int32_t column, void *data);   // 0x009AB198
	virtual void *GetColumnExtraData(int32_t column);   // 0x009AB1DC
	virtual bool SetRowExtraData(int32_t row, void *data);   // 0x009AB1FA
	virtual void *GetRowExtraData(int32_t row);   // 0x009AB23E
	virtual bool SetExtraData(void *data);   // 0x009A6D2D
	virtual void *GetExtraData();   // 0x009A6D43
	virtual bool GetCellExtraDataObject(int32_t column, int32_t row, uint32_t iid, void **outPtr);   // 0x009A6D4A
	virtual bool SetCellExtraDataObject(int32_t column, int32_t row, cIGZUnknown *object);   // 0x009A6D87
	virtual bool GetExtraDataObject(uint32_t iid, void **outPtr);   // 0x009A6E0F
	virtual bool SetExtraDataObject(cIGZUnknown *object);   // 0x009A6E22
	virtual void SortColumn(int32_t column, int32_t order, bool flag, SortCallback compare);   // 0x009ACED6
	virtual void SortRow(int32_t row, int32_t order, bool flag, SortCallback compare);   // 0x009AD1E8
	virtual bool FindCellText(const char *text, uint32_t length, int32_t firstColumn, int32_t columnCount, int32_t firstRow, int32_t rowCount, int32_t &column, int32_t &row, bool exact);   // 0x009A9892
	virtual bool SetOwnerDrawNotification(cIGZMessageTarget *target);   // 0x009A6E90
	virtual bool GetBufferToDrawTo(cIGZBuffer **buffer, cRZRect &area);   // 0x009A6EBD
	virtual bool SetScrollBarImageVertical(cIGZBuffer *image, const cRZRect &area);   // 0x009A6EF7
	virtual bool SetScrollBarImageHorizontal(cIGZBuffer *image, const cRZRect &area);   // 0x009A6F67
	virtual bool SetSoundID(int32_t index, int32_t soundID);   // 0x009A6EDA
	virtual bool MakeDropDown();   // 0x009A5F70
	virtual bool GetMatrixData(cRZSparseMatrix<CellData *> *&matrix);   // slot 140, 0x009A5F99
	virtual bool PlaySoundA(int32_t index);   // slot 141, 0x009A824E; PlaySound after a macro of windows.h

	// of cGZWin
	virtual bool DoMessage(cGZMessage &msg);   // 0x009A7665
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x009A6224
	virtual bool GZPaint();   // 0x009AF168
	virtual void SetFillColor(uint32_t nativeColor);   // 0x009A62CF
	virtual bool GZOnCharacter(uint8_t character);   // 0x009A5F1E
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009A8D6D
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009A77ED
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);   // 0x009A7E0C
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);   // 0x009A7E2F
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x009A9F6A
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);   // 0x009A7826
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x009A79E6
	virtual bool GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta);   // 0x009A5F7D
	virtual ~cGZWinGrid();   // 0x009ABF83

	void Finalize();   // 0x009A5CD7, our name
	void SetDefaultFormatting();   // 0x009A5CEE
	void ScrollPageVertically(bool backward);   // 0x009A5F23, our name
	void ScrollPageHorizontally(bool backward);   // 0x009A5F48, our name
	void RequestRedraw();   // 0x009A5FAA, our name
	void CalcCellDrawingParams(const cIGZString &text, const OwnerDrawInfo &info, cRZRect &rect, int32_t &style, uint32_t &color, uint32_t &background);   // 0x009A5FE3
	void DrawCellBackground(OwnerDrawInfo &info);   // 0x009A60BB
	void PlaceCellWindow(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH);   // 0x009A6C45
	bool AddScrollBar(bool vertical, bool horizontal);   // 0x009A6FD7
	bool RemoveScrollBar(bool vertical, bool horizontal);   // 0x009A7178
	bool SetScrollBarValues();   // 0x009A71FD
	bool SetScrollBarPositions();   // 0x009A7405
	void DrawCell(OwnerDrawInfo &info);   // 0x009A7E52
	bool TestForPossibleScrollBarAdditionOrRemoval();   // 0x009A82C6
	void DoArrowKey(uint32_t key, uint32_t modifiers);   // 0x009A85B6
	void DoCellWindowMove(CellData *data);   // 0x009A8F7A
	void DoWindowAddition(int32_t column, int32_t row, cIGZWin *win, bool sizeW, bool sizeH);   // 0x009AA91A
	void PlaceAllCellWindows();   // 0x009AA991
	bool DisposeOfCellData(int32_t column, int32_t row, CellData *data, bool freeData);   // 0x009AAB01
	bool CopyCellData(int32_t fromColumn, int32_t fromRow, CellData *from, int32_t toColumn, int32_t toRow, CellData *to);   // 0x009AB46A
	bool DisposeOfAllCellData();   // 0x009ABAEF
	void SetSizeCachedActualForRow(int32_t first, int32_t count, int32_t size);   // 0x009ACC5A
	void SetSizeCachedActualForColumn(int32_t first, int32_t count, int32_t size);   // 0x009ACD43
	bool CopyCellData(int32_t fromColumn, int32_t fromRow, int32_t toColumn, int32_t toRow, bool copy);   // 0x009AD512
	int32_t GetColumnWidthInternal(int32_t column);   // 0x009AD684
	int32_t CalculateCellHeight(int32_t column, int32_t row, CellData *data);   // 0x009AD6FA
	bool MakeRoom(int32_t column, int32_t row, int32_t count, int32_t mode);   // 0x009ADE44
	bool MakeRoomForRow(int32_t row, int32_t count, int32_t mode);   // 0x009AE282
	bool MakeRoomForColumn(int32_t column, int32_t count, int32_t mode);   // 0x009AE2EF
	int32_t GetRowHeightInternal(int32_t row);   // 0x009AE387
	bool RecalculateAll();   // 0x009AEE63

protected:
	// what a point of the grid hits
	struct Hit
	{
		Hit() : result(0) { cell.column = -1; cell.row = -1; }

		int32_t result;   // 0: none of these, 1: outside the grid, 2: a row heading, 3: a column heading, 4: the corner of both, 5: a cell (0x009A7C69)
		CellCoordinates cell;
	};

	uint32_t flags;                                      // +0xDC
	int32_t unknown_0xE0;
	bool layoutDirty;                                    // +0xE4
	int32_t pauseCount;                                  // +0xE8
	bool redrawPending;                                  // +0xEC
	int32_t gutters[4];                                  // +0xF0
	int32_t cellGutters[4];                              // +0x100
	int32_t headerSizes[2];                              // +0x110
	int32_t gridWidth;                                   // +0x118
	int32_t gridHeight;                                  // +0x11C
	int32_t cellWidth;                                   // +0x120
	int32_t cellHeight;                                  // +0x124
	int32_t scrollX;                                     // +0x128, the first visible column
	int32_t scrollY;                                     // +0x12C, the first visible row
	float visibleColumns;                                // +0x130
	float visibleRows;                                   // +0x134
	int32_t columnLimit;                                 // +0x138
	int32_t rowLimit;                                    // +0x13C
	int32_t defaultColumnWidth;                          // +0x140
	int32_t defaultRowHeight;                            // +0x144
	uint32_t outlineColor;                               // +0x148
	uint32_t gridColorA;                                 // +0x14C
	uint32_t gridColorB;                                 // +0x150
	int32_t gridLineWidthA;                              // +0x154
	int32_t gridLineWidthB;                              // +0x158
	int32_t recentColumn;                                // +0x15C
	int32_t recentRow;                                   // +0x160
	cIGZBuffer *backgroundBitmap;                        // +0x164
	cIGZMessageTarget *ownerDrawTarget;                  // +0x168
	uint32_t unknown_0x16C;
	cRZTimer clickTimer;                                 // +0x170
	int32_t extraDataKind;                               // +0x188, 1: pointers, 2: counted objects (0x009A6D87)
	int32_t selectionRule;                               // +0x18C, 0: by column, 1: by row, others: single cells
	int32_t maxSelection;                                // +0x190
	std::list<CellCoordinates> selection;                // +0x194
	int32_t defaultTextAlignment;                        // +0x198
	cRZSparseMatrix<CellFormatExtra> columnFormats;      // +0x19C, in row 0
	cRZSparseMatrix<CellFormatExtra> rowFormats;         // +0x1C0, in column 0
	cRZSparseMatrix<CellData *> cells;                   // +0x1E4
	CellFormat defaultFormat;                            // +0x208
	std::set<CellData> windowCells;                      // +0x22C, copies of the cells that hold a window, ordered by the window
	Hit lastHit;                                         // +0x238
	Hit hit244;                                          // +0x244
	std::map<uint32_t, void *> rowExtraData;             // +0x250
	std::map<uint32_t, void *> columnExtraData;          // +0x25C
	cIGZUnknown *extraData;                              // +0x268
	cIGZUnknown *scrollBarV;                             // +0x26C
	cIGZUnknown *scrollBarH;                             // +0x270
	cIGZBuffer *scrollImageV;                            // +0x274
	cIGZBuffer *scrollImageH;                            // +0x278
	cRZRect scrollImageAreaV;                            // +0x27C
	cRZRect scrollImageAreaH;                            // +0x28C
	uint32_t soundIDs[3];                                // +0x29C
	std::map<uint32_t, cRZString> columnHeadings;        // +0x2A8
	std::map<uint32_t, cRZString> rowHeadings;           // +0x2B4
	CellFormat headingFormat;                            // +0x2C0
	uint32_t unknown_0x2E4;

	friend struct cGZWinGridLayout;
};

struct cGZWinGridLayout
{
	typedef char AtFlags[offsetof(cGZWinGrid, flags) == 0xDC ? 1 : -1];
	typedef char AtColumnLimit[offsetof(cGZWinGrid, columnLimit) == 0x138 ? 1 : -1];
	typedef char AtClickTimer[offsetof(cGZWinGrid, clickTimer) == 0x170 ? 1 : -1];
	typedef char AtSelection[offsetof(cGZWinGrid, selection) == 0x194 ? 1 : -1];
	typedef char AtCells[offsetof(cGZWinGrid, cells) == 0x1E4 ? 1 : -1];
	typedef char AtDefaultFormat[offsetof(cGZWinGrid, defaultFormat) == 0x208 ? 1 : -1];
	typedef char AtLastHit[offsetof(cGZWinGrid, lastHit) == 0x238 ? 1 : -1];
	typedef char AtScrollBarV[offsetof(cGZWinGrid, scrollBarV) == 0x26C ? 1 : -1];
	typedef char AtHeadingFormat[offsetof(cGZWinGrid, headingFormat) == 0x2C0 ? 1 : -1];
	typedef char Size[sizeof(cGZWinGrid) == 0x2E8 ? 1 : -1];
};

#endif
