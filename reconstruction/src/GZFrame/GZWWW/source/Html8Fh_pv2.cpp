// flags: o1
// cHTMLDocument::InsertTextSegment (0x8FE6E2): builds a 0x58-byte item from the view's
// members at +0x130/+0x158 and the first argument, then hands it to the sink.
class cHTMLDocument;
struct cHTMLElement;
#include "cHtmlSink.h"

struct cHtmlItem58
{
	char b[0x58];
	cHtmlItem58(cHTMLDocument *view, void *arg, void *ref130, void *val158);   // 0x00908CA6
};

class cHTMLDocument
{
public:
	void InsertTextSegment(void *dst, cHTMLElement *sink);   // 0x008FE6E2
	char unknown_0x00[0x130];
	void *f130;
	char pad_0x134[0x158 - 0x134];
	void *f158;
};

#pragma code_seg(".text$008FE6E2")
void cHTMLDocument::InsertTextSegment(void *dst, cHTMLElement *sink)
{
	cHtmlItem58 *item = new cHtmlItem58(this, dst, &f130, f158);
	((cHtmlSink *)sink)->Add((cHTMLElement *)item);
}
#pragma code_seg()
