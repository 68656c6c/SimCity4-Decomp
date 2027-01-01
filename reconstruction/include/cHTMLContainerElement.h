#ifndef SC4_CHTMLCONTAINERELEMENT_H
#define SC4_CHTMLCONTAINERELEMENT_H

#include <vector>
#include "cHTMLElement.h"

struct cHTMLDrawContext;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cHTMLContainerElement.
class cHTMLContainerElement : public cHTMLElement
{
public:
	cHTMLContainerElement(int itemId);   // 0x008FECBD
	virtual int HitTest(cHTMLElement **hit, int x, int y);   // 0x009083E7 (override; not matched yet)
	virtual ~cHTMLContainerElement();
	virtual void Insert(cHTMLElement *child);
	virtual bool Slot2() { return true; }
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Slot4();
	virtual void Draw(cHTMLDrawContext *ctx);
	virtual void SetLinkColor(int arg);

	void ResetChildren(cHTMLDrawContext *ctx);   // 0x00909299
	void PostLayoutContainer();               // 0x009092BE
	void DrawChildren(cHTMLDrawContext *ctx);    // 0x00909263

	// variants of Layout/Draw used by the derived container classes
	void LayoutLine(cHTMLDrawContext *ctx);      // 0x009096A4
	void LayoutIndent(cHTMLDrawContext *ctx);    // 0x009096E6
	void LayoutBlock(cHTMLDrawContext *ctx);     // 0x0090971E
	void LayoutHeading(cHTMLDrawContext *ctx);   // 0x0090996D
	void LayoutPlain(cHTMLDrawContext *ctx);     // 0x009092F8
	void LayoutStyled(cHTMLDrawContext *ctx);    // 0x009099E2
	void DrawEnsured(cHTMLDrawContext *ctx);     // 0x009099C1
	void DrawIfSet(cHTMLDrawContext *ctx);       // 0x00908F85

	bool HasChildren() const { return children.size() > 0; }   // our name

protected:
	std::vector<cHTMLElement *> children;   // +0x1C
};

#endif
