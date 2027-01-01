#ifndef SC4_CHTMLDOCUMENT_H
#define SC4_CHTMLDOCUMENT_H

#include <stddef.h>
#include <hash_map>
#include <map>
#include <set>
#include <vector>
#include "cIGZMessageTarget2.h"
#include "cIHTMLDocument.h"
#include "cRZCriticalSection.h"
#include "cRZString.h"

class cGZWinHTML;
class cHTMLAnchor;
class cHTMLElement;
class cHtmlRow;
class cHtmlSink;
class cIGZGraphicSystem;
class cIGZWWWSystem;
struct tURLToImageMapItem;

struct cRZStringHash
{
	size_t operator()(const cRZString &key) const;
};

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cHTMLDocument.
// Vtables 0x00ACD938 and, for the message target at +4, 0x00ACD928; 0x1C4 bytes. Bases: Mac hierarchy.
class cHTMLDocument : public cIHTMLDocument, public cIGZMessageTarget2
{
public:
	cHTMLDocument();                           // 0x00905AC5
	virtual ~cHTMLDocument();                  // 0x009005AD, deleting 0x009010E1
	virtual bool QueryInterface(uint32_t riid, void **ppvObj);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool DoMessage(cIGZMessage2 *message);
	virtual const cRZString &GetDocument();   // 0x009006B4
	virtual bool SetDocument(const cRZString &text);
	virtual int GetFontSizeTable(uint32_t *sizes, int count);
	virtual void SetFontSizeTable(const uint32_t *sizes, int count);   // 0x008FEEB8
	virtual bool ParseSGMLElements(const cRZString &text);   // 0x00908122
	virtual bool ParseSGMLDocumentType();      // 0x008FFF91
	virtual bool ParseHTMLDocument();          // 0x0090818E
	virtual bool ParseTextDocument();          // 0x00905985
	virtual cHTMLBODY *GetBody();
	virtual cHTMLElement *FindAnchor(const cIGZString &name);   // 0x008FE89E
	virtual bool IsLaidOut();
	virtual void MarkPageLayoutStatus(bool value);
	virtual void RequestImage(cHTMLImageRequester *requester, const cRZString &url);   // 0x009059FC
	virtual void InvalidateVisual();
	virtual int GetActiveLinkColor();
	virtual int GetVisitedLinkColor();
	virtual bool IsBlinkingPresent();
	virtual bool GetBaseURL(cRZString &url);
	virtual void GetDefaultVariableWidthFontInfo(cRZString &fontName, uint32_t &fontSize);
	virtual void GetDefaultFixedWidthFontInfo(cRZString &fontName, uint32_t &fontSize);

	bool Init(cGZWinHTML *window, cIGZWWWSystem *system, const cRZString &baseURL);   // 0x009007CA
	bool Shutdown();                           // 0x00900357
	static void InitTagList();                 // 0x00902D4F

	void GetToken(int flag);                   // 0x00905CF0
	bool ParseTR(int arg);                 // 0x009064B0
	bool SkipUntilToken(int c);                     // 0x009065C5
	bool ParseDIVActual(int arg, int c, int flag);  // 0x009065FD
	bool ParseSELECT(int arg);                  // 0x00906AFF
	bool StateB(int arg);                  // 0x0090689F
	bool StateC(int arg);                  // 0x00907D6B
	bool StateD(int arg);                  // 0x008FF82E

	bool ParseINLINE(cHTMLElement *item);        // 0x00907CCA (F907CCA)
	void InsertTextSegment(void *dst, cHTMLElement *item);  // 0x008FE6E2
	bool SkipA(cHtmlSink *sink);
	bool ListA(cHtmlSink *sink);
	bool ListB(cHtmlSink *sink);
	bool ParseOPTION(cHtmlSink *sink);
	bool ParseX();
	bool ParseBLOCK(cHTMLElement *item);  // 0x00907135 (F907135)
	bool ParseV(cHtmlSink *sink);
	bool ParseBlock(cHtmlSink *sink);
	bool ParseBlock2(cHTMLElement *item);
	bool ParseTable(cHtmlSink *sink);
	bool ParseTD(cHtmlRow *row);

	bool ParseFLOW(cHTMLElement *cell);   // 0x008FEEFA
	bool ParseSpan(cHtmlSink *sink);
	bool ParseList2(cHtmlSink *sink);
	bool TokenEq();
	bool ParseSPECIAL(int arg);
	bool ParseA(cHtmlSink *sink);
	bool ParseIMG(int arg);
	bool F8FF725(int arg);
	bool F9075FD(int arg);
	bool ParseMAP(cHtmlSink *sink);
	void EndTagX(const char *a, const char *b);   // 0x008FF7FD
	bool ParseAREA(cHTMLElement *item);   // 0x0090083A
	bool ParseU(cHtmlSink *sink);
	bool ParseY(cHTMLElement *item);
	bool ParseSELECT(cHtmlSink *sink);
	bool ParseDIV(int arg);
	bool FindAttribute(const char *name, cRZString *out, int flag);  // 0x0090072C
	void Reset();   // 0x00902D28
	void Update();  // 0x00900E5F
	bool IsEqualsToken();
	bool EndTagA(int arg);
	bool EndTagB(int arg);
	bool EndTagC(int arg);
	bool TokenAny(int arg);
	bool ParseFORMCTRL(int arg);
	bool DispatchB(int arg);

	std::map<cRZString, tURLToImageMapItem *> urlToImageMap;   // +0x08
	cHTMLBODY *body;                      // +0x14, deleted by Shutdown
	bool initialized;                     // +0x18
	uint32_t refCount;                    // +0x1C (AddRef, 0x008FE79A)
	uint32_t field_0x20;
	uint32_t field_0x24;
	bool dirty;                           // +0x28
	bool laidOut;                         // +0x29
	bool needsTimer;                      // +0x2A
	cGZWinHTML *window;                   // +0x2C
	cIGZWWWSystem *system;                // +0x30
	cRZCriticalSection criticalSection;   // +0x34
	cIGZGraphicSystem *graphicSystem;     // +0x3C
	cRZString proportionalFontName;       // +0x40
	uint32_t proportionalFontSize;        // +0x54
	cRZString fixedFontName;              // +0x58
	uint32_t fixedFontSize;               // +0x6C
	cRZString field_0x70;
	cRZString field_0x84;
	cRZString field_0x98;
	std::vector<void *> field_0xac;       // (the element types of the vectors are not known)
	cRZString *documentURL;               // +0xB8, the base of relative links (0x009007A1, 0x00907A47)
	std::vector<void *> field_0xbc;
	std::vector<cHTMLAnchor *> anchors;   // +0xC8 (0x00907A47, 0x008FE89E)
	cRZString field_0xd4;
	int state;                            // +0xE8
	cRZString field_0xec;
	cRZString field_0x100;
	std::hash_map<cRZString, cRZString, cRZStringHash> field_0x114;
	uint32_t field_0x128;
	uint32_t field_0x12c;
	cRZString field_0x130;
	uint32_t field_0x144[5];
	uint32_t field_0x158;
	std::vector<void *> field_0x15c;
	std::vector<void *> field_0x168;
	std::vector<void *> field_0x174;
	cRZString text;                       // +0x180, GetDocument
	uint32_t field_0x194;
	std::set<cRZString> field_0x198;
	uint32_t field_0x1a4;
	uint32_t fontSizes[7];                // +0x1A8
};
typedef char cHTMLDocument_state_at_0xE8[offsetof(cHTMLDocument, state) == 0xe8 ? 1 : -1];
typedef char cHTMLDocument_has_0x1C4_bytes[sizeof(cHTMLDocument) == 0x1c4 ? 1 : -1];

#endif
