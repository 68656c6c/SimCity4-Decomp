// flags: o1
// Methods of the item class with id 0x10 (vtable 0x00ACE264; constructor in
// w8_html3.cpp): a container laid out inside a drawing context.
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLDrawContext.h"
#include "cHTMLElement.h"
#include "cHTMLContainerElement.h"

// graphics helper of the context (called through its vtable)

// a copy of a context for the duration of one item (0x68 bytes)
struct cHtmlSubCtx : public cHTMLDrawContext
{
	cHtmlSubCtx(cHTMLDrawContext *parent);   // 0x00909ECD
	~cHtmlSubCtx();                  // 0x008FB68A
	uint8_t rest[0x68 - sizeof(cHTMLDrawContext)];
};

class cHtmlItem10 : public cHTMLContainerElement
{
public:
	cHtmlItem10();
	virtual void Layout(cHTMLDrawContext *ctx);
	virtual void Slot4();
	virtual void Draw(cHTMLDrawContext *ctx);

	void Finish(cHTMLDrawContext *ctx);   // 0x00909089
protected:
	void *ptr28;
	int count2C;
	unsigned minWidth;     // +0x30
	unsigned handle;  // +0x34
	bool flag38;
	bool flag39;
};

#pragma code_seg(".text$0090A34F")
void cHtmlItem10::Layout(cHTMLDrawContext *ctx)
{
	cHtmlSubCtx sub(ctx);
	ResetChildren(&sub);
	sub.RenderLineElements(1);
	PostLayoutContainer();
	flag9 = false;
	flag8 = false;
	std::vector<cHTMLElement *>::iterator it = children.begin();
	std::vector<cHTMLElement *>::iterator end = children.end();
	area.left = area.top = area.right = area.bottom = 0;
	for (; it != end; ++it)
		if ((*it)->flag9)
			AddDrawRect(&(*it)->area);
	Finish(&sub);
	flag9 = true;
}

#pragma code_seg()
