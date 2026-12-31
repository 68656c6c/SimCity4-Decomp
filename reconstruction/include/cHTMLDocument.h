#ifndef SC4_CHTMLDOCUMENT_H
#define SC4_CHTMLDOCUMENT_H

class cHTMLElement;
class cHtmlRow;
class cHtmlSink;
class cRZString;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cHTMLDocument.
class cHTMLDocument
{
public:
	char pad_0x00[0x28];
	bool dirty;           // +0x28
	char pad_0x29[0xe8 - 0x29];
	int state;            // +0xE8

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
	bool ItemC(cHtmlSink *sink);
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
	bool DispatchC(int arg);
	bool ParseAnchor(cHtmlSink *sink);
	bool F900A58(int arg);
	bool F8FF725(int arg);
	bool F9075FD(int arg);
	bool ParseMap(cHtmlSink *sink);
	void EndTagX(const char *a, const char *b);   // 0x008FF7FD
	bool ParseAREA(cHTMLElement *item);   // 0x0090083A
	bool ParseU(cHtmlSink *sink);
	bool ParseY(cHTMLElement *item);
	bool ParseZ(cHtmlSink *sink);
	bool ParseW(int arg);
	bool FindAttribute(const char *name, cRZString *out, int flag);  // 0x0090072C
	bool SkipTo(int c);
	bool Reload();
	void Reset();   // 0x00902D28
	void Update();  // 0x00900E5F
	bool IsEqualsToken();
	bool EndTagA(int arg);
	bool EndTagB(int arg);
	bool EndTagC(int arg);
	bool TokenAny(int arg);
	bool DispatchA(int arg);
	bool DispatchB(int arg);
};

#endif
