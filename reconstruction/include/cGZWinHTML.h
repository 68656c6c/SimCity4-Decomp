#ifndef SC4_CGZWINHTML_H
#define SC4_CGZWINHTML_H
// cGZWinHTML (class 0xAA12E5F5): the window that shows an HTML document. Vtables 0x00ACD0D8, +0xD8 0x00ACD050, +0xDC 0x00ACD040; 0x468 bytes.
// Bases: Mac hierarchy, and QueryInterface (0x008FA40C): 0x22BA0121, 0x4A11FD4A, 0x452294AA. Method names: the Mac build
// (names/mac64_pairs.tsv, work/gx/classtables/fnslots.tsv) unless marked "our name"; the names of the fields are ours.
#include <stddef.h>
#include "cGZWin.h"
#include "cHTMLDrawContext.h"
#include "cIGZMessageTarget2.h"
#include "cIGZWinHTML.h"
#include "cRZCallbackTimer.h"
#include "cRZCriticalSection.h"
#include "cRZURL.h"

class cHTMLDocument;
class cHTMLElement;
class cIGZWinScrollbar;

class cGZWinHTML : public cGZWin, public cIGZWinHTML, public cIGZMessageTarget2
{
public:
	// bits of GetFlags; our names
	enum
	{
		kHorizontalScrollBar = 0x04,   // a scroll bar appears when the document is too wide
		kVerticalScrollBar = 0x08,
		kKeyboardScroll = 0x10,        // the keys move the text (0x008FB7FE)
		kFollowLinks = 0x20,
		kBorder = 0x40,
		kFillBackground = 0x80
	};
	// values of GetLoadStatus; our names
	enum { kNotLoaded = 0, kLoading = 1, kLoaded = 2 };
	// messages to the notification target; our names
	enum
	{
		kMessageKeyDown = 0xE4A85D8D,
		kMessageStateChanged = 0xE4A85D8F,   // window, new state, old state
		kMessageLinkJump = 0xE4A85D91
	};

	cGZWinHTML();                                              // 0x008FBC38
	virtual ~cGZWinHTML();                                     // 0x008FB6B2, deleting 0x008FBDA1 (still built from o1/cGZFont/F151_gdt.cpp)

	virtual bool QueryInterface(uint32_t iid, void **outPtr);  // 0x008FA40C
	virtual uint32_t AddRef();                                 // 0x008FB729
	virtual uint32_t Release();                                // 0x008FB72E

	virtual bool Init();                                       // 0x008FC0F6
	virtual bool Shutdown();                                   // 0x008FA329
	virtual void SetArea(int32_t left, int32_t top, int32_t right, int32_t bottom);   // 0x008FAC82
	virtual bool GZPaint();                                    // 0x008FB3F5
	virtual void SetFillColor(uint8_t red, uint8_t green, uint8_t blue);   // 0x008FA62A
	virtual bool GZOnKeyDown(uint32_t key, uint32_t modifiers);   // 0x008FB7FE
	virtual bool GZOnMouseDownL(int32_t x, int32_t y, uint32_t flags);   // 0x008FAAA8
	virtual bool GZOnMouseUpL(int32_t x, int32_t y, uint32_t flags);     // 0x008FAB08
	virtual bool GZOnMouseMove(int32_t x, int32_t y, uint32_t flags);    // 0x008FAB8B
	virtual bool GZOnMouseWheel(int32_t x, int32_t y, uint32_t flags, int32_t delta);   // 0x008FA4EE
	virtual bool GZOnCommand(uint32_t command, uint32_t data);   // 0x008FA9F4

	virtual cIGZWin *AsIGZWin();                               // 0x0095BA6F
	virtual bool SetWWWSystem(cIGZWWWSystem *system);          // 0x008FA5F3
	virtual uint32_t GetLoadStatus();                          // 0x008FB733
	virtual void GetScrollPosition(int32_t &x, int32_t &y);    // 0x008FA65C
	virtual void SetScrollPosition(int32_t x, int32_t y);      // 0x008FAD0E
	virtual bool GetAnchorPosition(const cIGZString &anchor, cRZRect &area);   // 0x008FA671
	virtual bool ScrollToAnchor(const cIGZString &anchor);     // 0x008FADE4
	virtual void GetDocumentSize(cRZSize &size);               // 0x008FB5E5
	virtual bool SetScrollBarImageVertical(cIGZBuffer *image, const cRZRect &area);     // 0x008FAEA0
	virtual bool SetScrollBarImageHorizontal(cIGZBuffer *image, const cRZRect &area);   // 0x008FAF21
	virtual bool GetScrollBarImageVertical(cIGZBuffer *&image, cRZRect &area) const;     // 0x008FA69F
	virtual bool GetScrollBarImageHorizontal(cIGZBuffer *&image, cRZRect &area) const;   // 0x008FA6C9
	virtual bool GetURL(cRZString &url);                       // 0x008FC327
	virtual bool GetNewURL(cRZString &url);                    // 0x008FC350
	virtual bool SetURL(const cRZString &url, bool reload);    // 0x008FBBF7
	virtual bool SetURL(cRZURL &url, bool reload);             // 0x008FB168
	virtual bool SetBaseURL(const cRZString &url);             // 0x008FBBB9
	virtual bool AppendToURL(const cRZString &suffix);         // 0x008FC2BD, our name
	virtual bool GetDocument(std::string &text);               // 0x008FC0C5
	virtual bool SetDocument(const std::string &text, const cRZString &baseURL);   // 0x008FBF73
	virtual void SetMissingBitmapPath(const cIGZString &path);   // 0x008FB73A
	virtual bool CancelCurrentLoadRequest();                   // 0x008FA9A7
	virtual bool DoLinkJump(const cIGZString &url);            // 0x008FB771
	virtual void SetFlag(int32_t flag);                        // 0x008FA45D
	virtual void SetFlags(int32_t flags);                      // 0x008FA4A8
	virtual void ClearFlag(int32_t flag);                      // 0x008FA478
	virtual bool IsFlagSet(int32_t flag);                      // 0x008FA495
	virtual int32_t GetFlags();                                // 0x0099BC53
	virtual void GetGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom);   // 0x008FA4BB
	virtual void SetGutters(int32_t left, int32_t top, int32_t right, int32_t bottom);       // 0x008FB127
	virtual void SetTextSizeTable(const uint32_t *sizes);      // 0x008FB66F

	virtual bool DoMessage(cIGZMessage2 *message);             // 0x008FBFE5, the answer of the web system

	bool InternalSetDocument(const std::string &text, const cRZString &baseURL);   // 0x008FBDE4
	bool SetHTMLPaintArea();                                   // 0x008FAC01, true if the area has changed
	bool AddScrollBar(bool vertical, bool horizontal);         // 0x008FAFA2
	void RemoveScrollBar(bool vertical, bool horizontal);      // 0x008FA6F3
	void SetScrollBarValues(bool rangeToo);                    // 0x008FA776
	void SetScrollBarSizes();                                  // 0x008FA88A
	bool TestForPossibleScrollBarAdditionOrRemoval();          // 0x008FB31A
	void RecalculateAll();                                     // 0x008FA559
	bool HitTestDocument(cHTMLElement **hit, int32_t x, int32_t y);   // 0x008FA57D, our name

	cHTMLDrawContext layout;             // +0xE0; r0 is the paint area in the window, r1 the part of the document it shows
	cHTMLDocument *document;             // +0x148
	cRZCriticalSection documentLock;     // +0x14C
	cRZRect rect154;
	cIGZCursor *linkCursor;              // +0x164
	cIGZCursor *normalCursor;            // +0x168
	cRZString missingBitmapPath;         // +0x16C
	int32_t htmlFlags;                   // +0x180, GetFlags
	int32_t gutterLeft;                  // +0x184
	int32_t gutterTop;
	int32_t gutterRight;
	int32_t gutterBottom;
	int32_t unknown194;
	int32_t unknown198;
	int32_t unknown19C;
	int32_t unknown1A0;
	cIGZWinScrollbar *verticalBar;       // +0x1A4
	cIGZWinScrollbar *horizontalBar;     // +0x1A8
	cIGZBuffer *verticalBarImage;        // +0x1AC
	cIGZBuffer *horizontalBarImage;      // +0x1B0
	cRZRect verticalBarImageArea;        // +0x1B4
	cRZRect horizontalBarImageArea;      // +0x1C4
	uint32_t borderColor;                // +0x1D4, handed to DrawRectangleOutline (0x00931180)
	cIGZUnknown *imageFactory;           // +0x1D8 (class 0xA2FFB5D3, interface 0x02FFBB60)
	cRZCallbackTimer refreshTimer;       // +0x1DC
	uint32_t textSizes[7];               // +0x204
	cRZURL baseURL;                      // +0x220
	cRZURL currentURL;                   // +0x2E0
	cRZURL newURL;                       // +0x3A0, the one that is loading
	cIGZWWWSystem *webSystem;            // +0x460
	int32_t documentState;               // +0x464, GetLoadStatus
};

struct cGZWinHTMLLayout
{
	typedef char AtDocument[offsetof(cGZWinHTML, document) == 0x148 ? 1 : -1];
	typedef char AtFlags[offsetof(cGZWinHTML, htmlFlags) == 0x180 ? 1 : -1];
	typedef char AtTimer[offsetof(cGZWinHTML, refreshTimer) == 0x1dc ? 1 : -1];
	typedef char Size[sizeof(cGZWinHTML) == 0x468 ? 1 : -1];
};

#endif
