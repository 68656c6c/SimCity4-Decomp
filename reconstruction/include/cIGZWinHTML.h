#ifndef SC4_CIGZWINHTML_H
#define SC4_CIGZWINHTML_H
// cIGZWinHTML (IID 0x4A11FD4A): the interface of the HTML window, 34 slots (vtable 0x00ACD050).
// Names and parameters: the Mac build (work/gx/classtables/fnslots.tsv, names/mac64_pairs.tsv) unless marked "our name".
// cl puts all overloads of a name where the first one stands, the last one declared first: SetURL is written in reverse.
#include <string>
#include "gzcom.h"

class cIGZBuffer;
class cIGZWWWSystem;
class cIGZWin;
class cRZString;
class cRZURL;
struct cRZRect;
struct cRZSize;

class cIGZWinHTML : public cIGZUnknown
{
public:
	virtual cIGZWin *AsIGZWin() = 0;   // slot 3; 0x0095BA6F returns the window; the name is that of cIGZWinScrollbar's slot 3
	virtual bool SetWWWSystem(cIGZWWWSystem *system) = 0;
	virtual uint32_t GetLoadStatus() = 0;
	virtual void GetScrollPosition(int32_t &x, int32_t &y) = 0;
	virtual void SetScrollPosition(int32_t x, int32_t y) = 0;
	virtual bool GetAnchorPosition(const cIGZString &anchor, cRZRect &area) = 0;
	virtual bool ScrollToAnchor(const cIGZString &anchor) = 0;
	virtual void GetDocumentSize(cRZSize &size) = 0;   // slot 10
	virtual bool SetScrollBarImageVertical(cIGZBuffer *image, const cRZRect &area) = 0;
	virtual bool SetScrollBarImageHorizontal(cIGZBuffer *image, const cRZRect &area) = 0;
	virtual bool GetScrollBarImageVertical(cIGZBuffer *&image, cRZRect &area) const = 0;
	virtual bool GetScrollBarImageHorizontal(cIGZBuffer *&image, cRZRect &area) const = 0;
	virtual bool GetURL(cRZString &url) = 0;
	virtual bool GetNewURL(cRZString &url) = 0;
	virtual bool SetURL(const cRZString &url, bool reload) = 0;   // slot 18
	virtual bool SetURL(cRZURL &url, bool reload) = 0;            // slot 17
	virtual bool SetBaseURL(const cRZString &url) = 0;
	virtual bool AppendToURL(const cRZString &suffix) = 0;     // slot 20, 0x008FC2BD, our name: appends to the current URL
	virtual bool GetDocument(std::string &text) = 0;
	virtual bool SetDocument(const std::string &text, const cRZString &baseURL) = 0;
	virtual void SetMissingBitmapPath(const cIGZString &path) = 0;   // a tail jump to the assignment of the string: a result cannot be excluded
	virtual bool CancelCurrentLoadRequest() = 0;
	virtual bool DoLinkJump(const cIGZString &url) = 0;
	virtual void SetFlag(int32_t flag) = 0;
	virtual void SetFlags(int32_t flags) = 0;
	virtual void ClearFlag(int32_t flag) = 0;
	virtual bool IsFlagSet(int32_t flag) = 0;
	virtual int32_t GetFlags() = 0;   // slot 30
	virtual void GetGutters(int32_t &left, int32_t &top, int32_t &right, int32_t &bottom) = 0;
	virtual void SetGutters(int32_t left, int32_t top, int32_t right, int32_t bottom) = 0;
	virtual void SetTextSizeTable(const uint32_t *sizes) = 0;
};

#endif
