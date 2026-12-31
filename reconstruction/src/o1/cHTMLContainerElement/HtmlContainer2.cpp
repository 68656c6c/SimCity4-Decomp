// flags: o1
// cHTMLContainerElement (name inferred): an HTML layout item that owns a list of
// child items (vtable 0x00ACD5E8). It forwards the item protocol to its
// children and keeps the union of their areas.
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLDrawContext.h"
#include "cHTMLElement.h"
#include "cHTMLContainerElement.h"

void __stdcall UnionRect(cRZRect *dst, const cRZRect *src);   // 0x005DC980

#pragma code_seg(".text$008FECBD")
cHTMLContainerElement::cHTMLContainerElement(int itemId) : cHTMLElement(itemId)
{
}
#pragma code_seg()
