#ifndef SC4_CHTMLELEMENT_H
#define SC4_CHTMLELEMENT_H

#include "cRZRect.h"

struct cHTMLDrawContext;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cHTMLElement.
class cHTMLElement
{
public:
	cHTMLElement(int itemId);
	virtual ~cHTMLElement() {}
	virtual void Insert(cHTMLElement *child) {}
	virtual bool Slot2() { return false; }
	virtual void Layout(cHTMLDrawContext *ctx) {}
	virtual void Slot4() {}
	virtual void Draw(cHTMLDrawContext *ctx) {}
	virtual bool IsLeaf() { return false; }
	virtual int HitTest(cHTMLElement **hit, int x, int y);
	virtual void Slot8(cHTMLDrawContext *ctx) {}   // mouse button down on the element (0x008FAAA8)
	virtual void Slot9(cHTMLDrawContext *ctx) {}   // mouse button up on the element (0x008FAB08)
	virtual void SetLinkColor(int arg) {}

	bool Visible(cHTMLDrawContext *ctx);   // 0x00908F93
	void AddDrawRect(const cRZRect *r);  // 0x009084A0

public:
	int id;          // +0x04
	bool flag8;      // +0x08
	bool flag9;      // +0x09
	cRZRect area;    // +0x0C
};

#endif
