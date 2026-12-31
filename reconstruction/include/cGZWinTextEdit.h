#ifndef SC4_CGZWINTEXTEDIT_H
#define SC4_CGZWINTEXTEDIT_H
// cGZWinTextEdit: the framework's text field, one line or many, with a caret, a selection, scroll bars and undo (class ID 0x231A1C58,
// constructor 0x009C01AF, 0x290 bytes), over the interface cIGZWinTextEdit (IID 0x231A1C57).
// cGZWin is the first base (vtable 0x00ADFBD0, 156 slots, the first 151 from cGZWin), the interface the second at +0xD8 (vtable 0x00ADFA68).
// Layout: the constructor builds the members that are objects, InitializeMemberVariables (0x009BFF6E) sets the others, and the interface
// has a getter for most of them; the program allocates 0x290 bytes for one.
// Slots: names and argument types come from the Mac build (work/gx/classtables, names/mac64_pairs.tsv), and every method pops the bytes of
// the arguments declared here. MSVC lays out each group of overloads in reverse, so SetFontColor, SetFillColor, GetText, SetText,
// InsertText and RemoveText stand here in that order. Return types come from the code where it shows them (it does not for
// the InsertText and RemoveText that take a line and a column: they only pass the call on); names of parameters, members and
// constants are ours.
#include <stddef.h>
#include <vector>
#include "gzcom.h"
#include "cGZWin.h"
#include "cIGZWinTextEdit.h"
#include "cRZAutoRefCount.h"
#include "cRZColor.h"
#include "cRZRect.h"
#include "cRZString.h"
#include "cRZTimer.h"

class cIGZBuffer;
class cIGZClipboardManager;
class cIGZFont;
class cIGZWinScrollbar;

// calls a function again and again, or once (constructor 0x00932C23, vtable 0x00AD1F14, 0x28 bytes); defaults: resolution 100,
// period 1000 milliseconds. SetResolution, SetPeriod, StartPeriodic and StartOneShot are Mac names, the other names are ours.
class cRZCallbackTimer
{
public:
	typedef void (__cdecl *CallbackFunction)(void *context);

	cRZCallbackTimer();
	virtual ~cRZCallbackTimer();
	virtual bool SetResolution(uint32_t resolution);
	virtual bool GetResolution(uint32_t &resolution);
	virtual bool SetPeriod(uint32_t period);
	virtual bool GetPeriod(uint32_t &period);
	virtual bool StartPeriodic(uint32_t period, cIGZUnknown *object);
	virtual bool StartOneShot(uint32_t delay, cIGZUnknown *object);
	virtual bool Stop();
	virtual bool IsRunning();                                                       // slot 8
	virtual bool SetCallbackFunction(CallbackFunction function, void *context);     // slot 9
	virtual bool vfn_0x28(CallbackFunction function, void *context);                // the same code as SetCallbackFunction
	virtual bool vfn_0x2C(bool enable);                                             // sets enabled, gets or releases the scheduler
	virtual cIGZUnknown *vfn_0x30();                                                 // returns scheduler

protected:
	bool enabled;                // +0x04
	CallbackFunction function;   // +0x08
	void *context;               // +0x0C
	uint32_t resolution;         // +0x10
	uint32_t period;             // +0x14
	bool running;                // +0x18
	bool oneShot;                // +0x19
	uint32_t handle;             // +0x1C, of the timer that runs; Stop hands it to the scheduler
	cIGZUnknown *scheduler;      // +0x20
	cIGZUnknown *object;         // +0x24
};

class cGZWinTextEdit : public cGZWin, public cIGZWinTextEdit
{
public:
	// The UI scripts set the first six (0x0094E7C8: colorfontnormal, colorfontnormalbkg, colorfontdisabled, colorfontdisabledbkg,
	// colorfonthilited, colorfonthilitedbkg); the last three have a pair of methods each.
	enum ColorIndex
	{
		kColorText = 0,
		kColorTextBackground = 1,
		kColorDisabled = 2,
		kColorDisabledBackground = 3,
		kColorHighlighted = 4,
		kColorHighlightedBackground = 5,
		kColorCaret = 6,
		kColorHighlightFill = 7,
		kColorOutline = 8
	};

	// In quotes the words of the UI scripts (vocabulary 0x00952046, table of flags 0x00AD56C8). The table
	// also has 0x2, 0x10 and 0x20; we did not find the words for them.
	enum
	{
		kFlagEditable = 0x1,                 // "editable"
		kFlagWrap = 0x2,                     // no horizontal scroll bar; lines break at the width (0x009BF3E0)
		kFlagHorizontalScrollBar = 0x4,      // "hscrollbar"
		kFlagVerticalScrollBar = 0x8,        // "vscrollbar"
		kFlagOutline = 0x10,                 // SetOutlineUse
		kFlagFill = 0x20,                    // paints the background image, or else the fill color
		kFlagCaretVisible = 0x40,            // "caretvisible"
		kFlagAllowInsert = 0x80,             // "allowinsert": the insert key works
		kFlagAllowUndo = 0x100,              // "allowundo"
		kFlagSingleLine = 0x200,             // "singleline": turns kFlagWrap and kFlagHorizontalScrollBar off
		kFlagNotifyOnReturn = 0x400,         // "notifyonreturn": message 0x9B1552D5
		kFlagNotifyOnChange = 0x800,         // "notifyonchange": message 0x9B1552D8
		kFlagEnableClipboard = 0x1000,       // "enableclipboard"
		kFlagPassword = 0x2000,              // "passwordmode": also sets kFlagSingleLine
		kFlagOverwrite = 0x4000,             // SetInsertMode(false)
		kFlagNotifyOnLostFocus = 0x8000,     // "notifyonlostfocus": message 0x9B1552D9
		kFlagAlwaysShowSelection = 0x10000,  // also without the focus (0x009BEA28)
		kFlagNotifyOnFocus = 0x20000         // message 0x9B1552DA (0x009BC75D)
	};

	// the insertion position with the selection; every undo step keeps one
	struct InsertionPosition
	{
		uint32_t line;
		uint32_t column;
		uint32_t index;
		uint32_t selectionStart;
		uint32_t selectionEnd;
	};

	// one undo or redo step: remove some text, then insert some (0x3C bytes)
	struct UndoRedoAction
	{
		UndoRedoAction();                                          // 0x009BE9CE
		UndoRedoAction(const UndoRedoAction &other);               // 0x009BF530
		UndoRedoAction &operator=(const UndoRedoAction &other);    // 0x009BFF03

		bool removes;                // +0x00
		uint32_t removeIndex;        // +0x04
		uint32_t removeLength;       // +0x08
		bool inserts;                // +0x0C
		uint32_t insertIndex;        // +0x10
		cRZString insertText;        // +0x14
		InsertionPosition position;  // +0x28
	};

	// a packed color, opaque black unless set (our name)
	struct TextColor
	{
		TextColor() : value(0xFF000000) {}   // 0x008FE5AC
		TextColor &operator=(uint32_t packed) { value = packed; return *this; }
		operator uint32_t() const { return value; }

		uint32_t value;
	};

	cGZWinTextEdit(int32_t flags);   // 0x009C01AF

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x009BC5E1
	virtual uint32_t AddRef();   // 0x008FB729
	virtual uint32_t Release();   // 0x008FB72E
	virtual bool DoMessage(cGZMessage &msg);   // 0x009BD0E1
	virtual bool Init();   // 0x009BFB9C
	virtual bool Shutdown();   // 0x009BD003
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x009BFCA5
	virtual uint32_t SetFlag(uint32_t flag, bool value);   // 0x009BC7DD
	virtual void ShowWindow();   // 0x009BE99F
	virtual cIGZString *GetCaption() const;   // 0x00994EB9, the text
	virtual cIGZString &SetCaption(const cIGZString &text);   // 0x00994EC0
	virtual bool GZPaint();   // 0x009BEA28
	virtual void SetFillColor(uint32_t color);   // 0x009BC8B8
	virtual bool SetFillColor(cRZColor color);   // 0x009BC8DB
	virtual bool GZOnCharacter(uint8_t character);   // 0x009C0996
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x009C0A95
	virtual bool GZOnKeyUp(uint32_t key, uint32_t modifiers);   // 0x009BC6B5
	virtual bool GZOnSetFocus(cIGZWin *lostFocus);   // 0x009BC75D
	virtual bool GZOnKillFocus(cIGZWin *gainedFocus);   // 0x009BC79D
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x009BE862
	virtual bool GZOnMouseDownR(int32_t x, int32_t y, uint32_t flags);   // 0x009BC6D8
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);   // 0x009BD1CD
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);   // 0x009BD1F6
	virtual bool GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta);   // 0x009BC705
	virtual ~cGZWinTextEdit();   // 0x009BFAE3

	// cIGZWinTextEdit
	virtual cIGZWin *AsIGZWin();   // 0x0095BA6F
	virtual void GetTextArea(cRZRect &area);   // 0x009BD19B
	virtual cIGZFont *GetFont();   // 0x009BD3B9
	virtual void SetFont(cIGZFont *font);   // 0x009BFDC6
	virtual bool SetFontStyle(uint32_t style);   // 0x009BC904, key of the font; 0: 0x68963C4C
	virtual bool GetFontStyle(uint32_t &style);   // 0x009BC94E, false if none is set
	virtual bool SetFontColor(uint32_t color);   // 0x009BD3C0, kColorText
	virtual bool SetFontColor(int32_t index, uint32_t color);   // 0x009BD3E1
	virtual bool GetFontColor(int32_t index, uint32_t &color);   // 0x009BD406
	virtual bool SetColor(int32_t index, cRZColor color);   // 0x009BC967
	virtual bool GetColor(int32_t index, cRZColor &color);   // 0x009BC97B
	virtual bool ClearFontColor(int32_t index);   // 0x009BD447, back to the default
	virtual void SetCaretColor(uint32_t color);   // 0x009BD37A
	virtual bool GetCaretColor(uint32_t &color) const;   // 0x009BD399
	virtual uint32_t GetHighlightFillColor();   // 0x009BD47F
	virtual void SetHighlightFillColor(uint32_t color);   // 0x009BD495
	virtual void GetBackgroundImage(cIGZBuffer *&image, bool &edgeImage);   // 0x009BC991
	virtual void SetBackgroundImage(cIGZBuffer *image, bool edgeImage);   // 0x009BC9AC, edgeImage: 3 by 3 parts, drawn as a frame (0x009BEA28)
	virtual bool ScrollLineUp();   // 0x009BDE57
	virtual bool ScrollLineDown();   // 0x009BDE87
	virtual bool ScrollToStart();   // 0x009BDFC7
	virtual bool ScrollToEnd();   // 0x009BE009
	virtual bool ScrollPageUp();   // 0x009BE063
	virtual bool ScrollPageDown();   // 0x009BE0A9
	virtual uint32_t GetMaximumTextToAllow();   // 0x00994E6A
	virtual void SetMaximumTextToAllow(uint32_t length);   // 0x00994E71
	virtual uint32_t GetFirstVisibleLine();   // 0x00994E7E
	virtual uint32_t GetLineCount();   // 0x00994FF2
	virtual uint32_t GetLineHeight();   // 0x00994E85
	virtual void SetOutlineUse(bool use, uint32_t color);   // 0x009BD4B4
	virtual void GetOutlineUse(bool &use, uint32_t &color) const;   // 0x009BD4E4
	virtual uint32_t GetTextGutterX();   // 0x0099357F
	virtual void SetTextGutterX(uint32_t width);   // 0x009BFE03
	virtual uint32_t GetTextGutterY();   // 0x00993586
	virtual void SetTextGutterY(uint32_t height);   // 0x009BCA09
	virtual bool ResizeWindowForExactLineHeights();   // 0x009BE111
	virtual const char *GetText();   // 0x009C32AC
	virtual void GetText(cIGZString &text);   // 0x0091880E
	virtual void GetText(char *text, uint32_t *length);   // 0x009BE2DB, length: room in, characters out
	virtual uint32_t GetTextLength();   // 0x00994A39
	virtual bool SetText(char *text, uint32_t length, bool notify);   // 0x009C04FE, length 0: up to the terminating zero
	virtual void SetText(const cIGZString &text, bool notify);   // 0x00994E8C
	virtual uint32_t InsertText(char *text, uint32_t length, uint32_t index);   // 0x009BF5B7
	virtual void InsertText(char *text, uint32_t length, uint32_t line, uint32_t column);   // 0x009BCA39
	virtual bool RemoveChar(uint32_t index, bool backwards, cIGZString *removed);   // 0x009BF776
	virtual uint32_t RemoveText(uint32_t index, uint32_t length, cIGZString *removed);   // 0x009BF8A8
	virtual uint32_t RemoveText(uint32_t line, uint32_t column, uint32_t length, cIGZString *removed);   // 0x009BCA6B
	virtual uint32_t RemoveText(uint32_t startLine, uint32_t startColumn, uint32_t endLine, uint32_t endColumn, cIGZString *removed);   // 0x009BCA9D
	virtual size_t FindText(const char *text, size_t length, size_t index, bool forward);   // 0x009BE96A
	virtual void GetIndexFromPosition(uint32_t &index, int32_t x, int32_t y);   // 0x009BD510
	virtual void GetColumnFromPosition(uint32_t line, uint32_t &column, int32_t x);   // 0x009BE179
	virtual void GetLineAndColumnFromPosition(uint32_t &line, uint32_t &column, int32_t x, int32_t y);   // 0x009BF162
	virtual void GetPositionFromLineAndColumn(uint32_t line, uint32_t column, int32_t &x, int32_t &y);   // 0x009BE239
	virtual void GetLineAndColumnFromIndex(uint32_t &line, uint32_t &column, uint32_t index);   // 0x009BD593
	virtual bool GetIndexFromLineAndColumn(uint32_t line, uint32_t column, uint32_t &index);   // 0x009BD610
	virtual uint32_t GetCharacterCountOfLine(uint32_t line);   // 0x009BD554
	virtual bool SetInsertMode(bool insert);   // 0x009BCAFE, false sets kFlagOverwrite
	virtual bool GetInsertMode();   // 0x009BCB14
	virtual bool SetInsertionIndex(uint32_t index);   // 0x009BD66E, -1: the end
	virtual bool GetInsertionIndex(uint32_t &index);   // 0x009BCB20
	virtual bool SetInsertionLineAndColumn(uint32_t line, uint32_t column);   // 0x009BD6B4
	virtual bool GetInsertionLineAndColumn(uint32_t &line, uint32_t &column);   // 0x009BCB2E
	virtual void IncrementInsertionPosition(int32_t count);   // 0x009BD7FA
	virtual void IncrementInsertionPositionByWord(int32_t count);   // 0x009BD89D
	virtual bool SetCaretPeriod(uint32_t period);   // 0x009BCB45, milliseconds, 250 to 10000
	virtual bool GetCaretPeriod(uint32_t &period);   // 0x009BCB9D
	virtual bool GetSelection(uint32_t &start, uint32_t &end);   // 0x009BCBAE
	virtual bool SetSelection(uint32_t start, uint32_t end);   // 0x009BD997
	virtual void SetFlag(int32_t flags);   // 0x009BC81C
	virtual void SetFlags(int32_t flags);   // 0x009BFCEF
	virtual void ClearFlag(int32_t flags);   // 0x009BC837
	virtual bool IsFlagSet(int32_t flags);   // 0x009BC854
	virtual int32_t GetFlags();   // 0x009D41A1
	virtual void SetMaxUndoLevelCount(uint32_t count);   // 0x00994ED7
	virtual uint32_t GetMaxUndoLevelCount() const;   // 0x00994EE4
	virtual bool Undo();   // 0x009C027E
	virtual bool Redo();   // 0x009C0396
	virtual bool GetScrollBarImageVertical(cIGZBuffer *&image, cRZRect &area);   // 0x009BC864
	virtual bool GetScrollBarImageHorizontal(cIGZBuffer *&image, cRZRect &area);   // 0x009BC88E
	virtual bool SetScrollBarImageVertical(cIGZBuffer *image, const cRZRect &area);   // 0x009BD278
	virtual bool SetScrollBarImageHorizontal(cIGZBuffer *image, const cRZRect &area);   // 0x009BD2F9
	virtual bool SetSoundID(int32_t sound, int32_t id);   // 0x009BCC57, sound: 0 to 3, the argument of PlaySoundA

	// its own slots
	virtual bool InitializeMemberVariables(int32_t flags);   // slot 151, 0x009BFF6E
	virtual bool ScrollLeft();   // slot 152, 0x009BDEC9
	virtual bool ScrollRight();   // slot 153, 0x009BDF39
	virtual void IncrementInsertionPositionByComposedCharacter(int32_t count);   // slot 154, 0x009BD71A
	virtual bool PlaySoundA(uint32_t sound);   // slot 155, 0x009BD9F2: 0: characters dropped, 1: no room or nothing to remove, 2: cannot move

	void ToggleCaretVisibility();   // 0x009BC60E
	void MakeCaretVisible();   // 0x009BC635
	bool StartCaretTimer(bool start);   // 0x009BC65C
	uint32_t CalculateVisibleWidth();   // 0x009BCBC5
	uint32_t CalculateVisibleHeight();   // 0x009BCC0E
	void StartScrollTimer();   // 0x009BCC74
	void StopScrollTimer();   // 0x009BCC93
	static void __cdecl ScrollTimerCallback(void *context);   // 0x009BCCAF
	void DoCursorScroll();   // 0x009BCCCE
	bool RemoveScrollBar(bool vertical, bool horizontal);   // 0x009BCDBA
	void SetScrollBarSizes();   // 0x009BCE3D
	void MoveInsertionPositionToBeforeReturnIfNecessary();   // 0x009BD0AF
	static void __cdecl CaretTimerCallback(void *context);   // 0x009BD16C
	void FixInsertionPositionIfBroken();   // 0x009BDA65
	uint32_t GetPixelWidthOfLongestLine(bool all);   // 0x009BDB00
	void GetHorizontalLineMetrics(uint32_t line, uint32_t scroll, uint32_t &start, uint32_t &end, int32_t &indent);   // 0x009BDB83
	void SetScrollBarValues(bool rangeToo);   // 0x009BDCD1
	uint32_t GetHorizontalScrollPixels();   // 0x009BDDC2
	void PutInsertionPositionInView();   // 0x009BE302
	bool AddScrollBar(bool vertical, bool horizontal);   // 0x009BE477
	uint32_t FixBadCharacterComposition(cRZString &text, const cRZString &before, uint32_t index);   // 0x009BE614
	bool SelectCurrentWord();   // 0x009BE6CE
	bool TestForPossibleScrollBarAdditionOrRemoval();   // 0x009BE7AF
	void UpdateScrollBarsAndWindowPosition();   // 0x009BE945
	void AddFirstLineLength();   // 0x009BE9ED
	void SetLineLength(uint32_t length, uint32_t line);   // 0x009BF2E5, our name
	uint32_t RemoveBadCharacters(char *text, uint32_t &length);   // 0x009BF335
	void CalculateAllLineLengths(uint32_t firstLine);   // 0x009BF3E0
	uint32_t RemoveBadCharacters(cRZString &text);   // 0x009BF578
	void RecalculateAll();   // 0x009BF98B
	bool AddUndoRecordForTextInsertion(const InsertionPosition &position, uint32_t index, const char *inserted, uint32_t insertedLength, const char *removed, uint32_t removedLength);   // 0x009C068D
	bool AddUndoRecordForTextTextDeletion(const InsertionPosition &position, uint32_t index, const char *removed, uint32_t length);   // 0x009C075F
	bool InsertTextHighLevel(const cRZString &added);   // 0x009C07E1

protected:
	friend struct cGZWinTextEditLayout;

	cRZString text;                             // +0xDC
	cRZString passwordText;                     // +0xF0, passwordCharacter as often as the text has characters
	char passwordCharacter;                     // +0x104, '*'
	std::vector<uint32_t> lineStarts;           // +0x108
	InsertionPosition insertion;                // +0x114
	int32_t editFlags;                          // +0x128
	int32_t characterSet;                       // +0x12C, from 0x00940DA8
	cRZString composedCharacter;                // +0x130, the bytes of a character that is not complete yet
	cRZString hyphen;                           // +0x144, "-"
	int32_t gutterX;                            // +0x158
	int32_t gutterY;                            // +0x15C
	int32_t visibleWidth;                       // +0x160
	int32_t visibleHeight;                      // +0x164
	int32_t visibleLineCount;                   // +0x168
	int32_t firstVisibleLine;                   // +0x16C
	int32_t preferredX;                         // +0x170, the caret keeps it from line to line; -1: not set
	int32_t firstVisibleColumn;                 // +0x174, with kFlagSingleLine
	int32_t horizontalScroll;                   // +0x178, in pixels, without kFlagSingleLine
	cIGZBuffer *backgroundImage;                // +0x17C
	bool backgroundIsEdgeImage;                 // +0x180
	uint32_t maxUndoLevelCount;                 // +0x184
	std::vector<UndoRedoAction> undoActions;    // +0x188
	std::vector<UndoRedoAction> redoActions;    // +0x194
	cRZAutoRefCount<cIGZFont> font;             // +0x1A0
	uint32_t fontStyle;                         // +0x1A4
	TextColor colors[9];                        // +0x1A8, by ColorIndex
	uint32_t lineHeight;                        // +0x1CC
	uint32_t maximumTextToAllow;                // +0x1D0
	cIGZWinScrollbar *verticalScrollBar;        // +0x1D4
	cIGZWinScrollbar *horizontalScrollBar;      // +0x1D8
	cIGZBuffer *verticalScrollBarImage;         // +0x1DC
	cIGZBuffer *horizontalScrollBarImage;       // +0x1E0
	cRZRect verticalScrollBarImageArea;         // +0x1E4
	cRZRect horizontalScrollBarImageArea;       // +0x1F4
	cRZTimer doubleClickTimer;                  // +0x208
	uint32_t doubleClickTime;                   // +0x220, milliseconds
	uint32_t caretPeriod;                       // +0x224, milliseconds
	bool caretVisible;                          // +0x228
	cRZCallbackTimer caretTimer;                // +0x22C
	cRZCallbackTimer scrollTimer;               // +0x254
	uint32_t soundIDs[4];                       // +0x27C
	cIGZClipboardManager *clipboard;            // +0x28C
};

struct cGZWinTextEditLayout
{
	typedef char AtText[offsetof(cGZWinTextEdit, text) == 0xDC ? 1 : -1];
	typedef char AtPasswordText[offsetof(cGZWinTextEdit, passwordText) == 0xF0 ? 1 : -1];
	typedef char AtPasswordCharacter[offsetof(cGZWinTextEdit, passwordCharacter) == 0x104 ? 1 : -1];
	typedef char AtLineStarts[offsetof(cGZWinTextEdit, lineStarts) == 0x108 ? 1 : -1];
	typedef char AtInsertion[offsetof(cGZWinTextEdit, insertion) == 0x114 ? 1 : -1];
	typedef char AtEditFlags[offsetof(cGZWinTextEdit, editFlags) == 0x128 ? 1 : -1];
	typedef char AtCharacterSet[offsetof(cGZWinTextEdit, characterSet) == 0x12C ? 1 : -1];
	typedef char AtComposedCharacter[offsetof(cGZWinTextEdit, composedCharacter) == 0x130 ? 1 : -1];
	typedef char AtHyphen[offsetof(cGZWinTextEdit, hyphen) == 0x144 ? 1 : -1];
	typedef char AtGutterX[offsetof(cGZWinTextEdit, gutterX) == 0x158 ? 1 : -1];
	typedef char AtGutterY[offsetof(cGZWinTextEdit, gutterY) == 0x15C ? 1 : -1];
	typedef char AtVisibleWidth[offsetof(cGZWinTextEdit, visibleWidth) == 0x160 ? 1 : -1];
	typedef char AtVisibleHeight[offsetof(cGZWinTextEdit, visibleHeight) == 0x164 ? 1 : -1];
	typedef char AtVisibleLineCount[offsetof(cGZWinTextEdit, visibleLineCount) == 0x168 ? 1 : -1];
	typedef char AtFirstVisibleLine[offsetof(cGZWinTextEdit, firstVisibleLine) == 0x16C ? 1 : -1];
	typedef char AtPreferredX[offsetof(cGZWinTextEdit, preferredX) == 0x170 ? 1 : -1];
	typedef char AtFirstVisibleColumn[offsetof(cGZWinTextEdit, firstVisibleColumn) == 0x174 ? 1 : -1];
	typedef char AtHorizontalScroll[offsetof(cGZWinTextEdit, horizontalScroll) == 0x178 ? 1 : -1];
	typedef char AtBackgroundImage[offsetof(cGZWinTextEdit, backgroundImage) == 0x17C ? 1 : -1];
	typedef char AtBackgroundIsEdgeImage[offsetof(cGZWinTextEdit, backgroundIsEdgeImage) == 0x180 ? 1 : -1];
	typedef char AtMaxUndoLevelCount[offsetof(cGZWinTextEdit, maxUndoLevelCount) == 0x184 ? 1 : -1];
	typedef char AtUndoActions[offsetof(cGZWinTextEdit, undoActions) == 0x188 ? 1 : -1];
	typedef char AtRedoActions[offsetof(cGZWinTextEdit, redoActions) == 0x194 ? 1 : -1];
	typedef char AtFont[offsetof(cGZWinTextEdit, font) == 0x1A0 ? 1 : -1];
	typedef char AtFontStyle[offsetof(cGZWinTextEdit, fontStyle) == 0x1A4 ? 1 : -1];
	typedef char AtColors[offsetof(cGZWinTextEdit, colors) == 0x1A8 ? 1 : -1];
	typedef char AtLineHeight[offsetof(cGZWinTextEdit, lineHeight) == 0x1CC ? 1 : -1];
	typedef char AtMaximumTextToAllow[offsetof(cGZWinTextEdit, maximumTextToAllow) == 0x1D0 ? 1 : -1];
	typedef char AtVerticalScrollBar[offsetof(cGZWinTextEdit, verticalScrollBar) == 0x1D4 ? 1 : -1];
	typedef char AtHorizontalScrollBar[offsetof(cGZWinTextEdit, horizontalScrollBar) == 0x1D8 ? 1 : -1];
	typedef char AtVerticalScrollBarImage[offsetof(cGZWinTextEdit, verticalScrollBarImage) == 0x1DC ? 1 : -1];
	typedef char AtHorizontalScrollBarImage[offsetof(cGZWinTextEdit, horizontalScrollBarImage) == 0x1E0 ? 1 : -1];
	typedef char AtVerticalScrollBarImageArea[offsetof(cGZWinTextEdit, verticalScrollBarImageArea) == 0x1E4 ? 1 : -1];
	typedef char AtHorizontalScrollBarImageArea[offsetof(cGZWinTextEdit, horizontalScrollBarImageArea) == 0x1F4 ? 1 : -1];
	typedef char AtDoubleClickTimer[offsetof(cGZWinTextEdit, doubleClickTimer) == 0x208 ? 1 : -1];
	typedef char AtDoubleClickTime[offsetof(cGZWinTextEdit, doubleClickTime) == 0x220 ? 1 : -1];
	typedef char AtCaretPeriod[offsetof(cGZWinTextEdit, caretPeriod) == 0x224 ? 1 : -1];
	typedef char AtCaretVisible[offsetof(cGZWinTextEdit, caretVisible) == 0x228 ? 1 : -1];
	typedef char AtCaretTimer[offsetof(cGZWinTextEdit, caretTimer) == 0x22C ? 1 : -1];
	typedef char AtScrollTimer[offsetof(cGZWinTextEdit, scrollTimer) == 0x254 ? 1 : -1];
	typedef char AtSoundIDs[offsetof(cGZWinTextEdit, soundIDs) == 0x27C ? 1 : -1];
	typedef char AtClipboard[offsetof(cGZWinTextEdit, clipboard) == 0x28C ? 1 : -1];
	typedef char Size[sizeof(cGZWinTextEdit) == 0x290 ? 1 : -1];
	typedef char ActionSize[sizeof(cGZWinTextEdit::UndoRedoAction) == 0x3C ? 1 : -1];
};

#endif
