#ifndef SC4_CIHTMLDOCUMENT_H
#define SC4_CIHTMLDOCUMENT_H
// cIHTMLDocument: the first base of cHTMLDocument (Mac hierarchy), 24 slots (vtable 0x00ACD938).
// Names of slots 4 to 11, 13 and 15 to 23: the Mac build (work/gx/classtables/fnslots.tsv, names/mac64_pairs.tsv, work/gx/winmac.tsv).
#include "gzcom.h"

class cHTMLBODY;
class cHTMLElement;
class cHTMLImageRequester;
class cIGZString;
class cRZString;

class cIHTMLDocument : public cIGZUnknown
{
public:
	virtual ~cIHTMLDocument() {}
	virtual const cRZString &GetDocument() = 0;   // slot 4; 0x009006B4 returns +0x180
	virtual bool SetDocument(const cRZString &text) = 0;
	virtual int GetFontSizeTable(uint32_t *sizes, int count) = 0;
	virtual void SetFontSizeTable(const uint32_t *sizes, int count) = 0;
	virtual bool ParseSGMLElements(const cRZString &text) = 0;   // slot 8
	virtual bool ParseSGMLDocumentType() = 0;
	virtual bool ParseHTMLDocument() = 0;
	virtual bool ParseTextDocument() = 0;
	virtual cHTMLBODY *GetBody() = 0;   // slot 12, our name: 0x009D4714 returns +0x14
	virtual cHTMLElement *FindAnchor(const cIGZString &name) = 0;
	virtual bool IsLaidOut() = 0;   // slot 14, our name: 0x00995E67 returns +0x29
	virtual void MarkPageLayoutStatus(bool value) = 0;   // slot 15, 0x009006C0
	virtual void RequestImage(cHTMLImageRequester *requester, const cRZString &url) = 0;   // slot 16, 0x009059FC (parameters by its code)
	virtual void InvalidateVisual() = 0;   // 0x008FE6D0: InvalidateSelfAndParents of the window
	virtual int GetActiveLinkColor() = 0;   // 0x009006CA returns the global at 0x00B6249C
	virtual int GetVisitedLinkColor() = 0;   // 0x009006D0 returns the global at 0x00B62498
	virtual bool IsBlinkingPresent() = 0;   // slot 20, 0x009006D6 returns the byte at 0x2A
	virtual bool GetBaseURL(cRZString &url) = 0;   // 0x009007A1: the document's own URL
	virtual void GetDefaultVariableWidthFontInfo(cRZString &fontName, uint32_t &fontSize) = 0;   // 0x009006F2: the proportional font
	virtual void GetDefaultFixedWidthFontInfo(cRZString &fontName, uint32_t &fontSize) = 0;   // 0x0090070F: the fixed font
};

#endif
