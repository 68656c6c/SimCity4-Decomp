#ifndef SC4_CHTMLANCHOR_H
#define SC4_CHTMLANCHOR_H
// cHTMLAnchor (item id 0x04, vtable 0x00ACE290): the A element. Name: Mac build (0x009087A7, work/gx/winmac.tsv).
// The strings are the attributes ParseA reads (0x00907A47).
#include "cHTMLContainerElement.h"
#include "cRZString.h"

class cHTMLAnchor : public cHTMLContainerElement
{
public:
	cHTMLAnchor();                          // 0x009087A7
	virtual ~cHTMLAnchor();                 // 0x009087D6
	virtual bool IsLeaf();                  // 0x009087C6
	virtual void Slot8(cHTMLDrawContext *ctx);
	virtual void Slot9(cHTMLDrawContext *ctx);

	void SetHRef(const cRZString &text);      // 0x008FFE8F, our name
	void SetFullURL(const cRZString &text);   // 0x008FFEB8, our name
	void SetName(const cRZString &text);      // 0x008FFEE1, our name

	cRZString *href;      // +0x28, as written
	cRZString *fullURL;   // +0x2C, resolved against the document's base
	cRZString *name;      // +0x30
};

#endif
