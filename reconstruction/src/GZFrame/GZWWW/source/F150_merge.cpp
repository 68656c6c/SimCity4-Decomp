// flags: o1
// cHTMLContainerElement (name inferred): an HTML layout item that owns a list of
// child items (vtable 0x00ACD5E8). It forwards the item protocol to its
// children and keeps the union of their areas.
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLDrawContext.h"
#include "cHTMLElement.h"

#pragma code_seg(".text$009084A0")
void cHTMLElement::AddDrawRect(const cRZRect *r)
{
	if (!r->IsEmpty())
	{
		if (flag8)
			area.Unite(&area, r);
		else
		{
			area = *r;
			flag8 = true;
		}
	}
}

#pragma code_seg()
