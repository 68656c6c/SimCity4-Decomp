#include "cSTETerrainView3D.h"

extern unsigned int DAT_00b4c744_0075AA60;                       // last cell of a row

// Here ecx is left alone up to the call of AddCellSpan() (values that cl would put into ecx go to edx), so both are members and `this` is passed on,
// although neither of them reads it.
#pragma code_seg(".text$0075AA60")
void cSTETerrainView3D::AddTextureSpan(std::list<cSTETerrainView3D::tTextureSpans> &spansOfRow, unsigned long texture, int32_t first, int32_t last)
{
	tCellSpan span;
	span.first = --first;
	span.last = ++last;
	if (first < 0)
		span.first = 0;
	if (last > DAT_00b4c744_0075AA60)
		span.last = DAT_00b4c744_0075AA60;
	std::list<cSTETerrainView3D::tTextureSpans>::iterator it;
	for (it = spansOfRow.begin(); it != spansOfRow.end(); ++it)
	{
		tTextureSpans &textureSpans = *it;                // its address is taken before the first compare, for the call
		if (textureSpans.texture == texture)
		{
			AddCellSpan(textureSpans, span);
			return;
		}
		if (textureSpans.texture > texture)
			break;
	}
	tTextureSpans &added = *spansOfRow.insert(it, tTextureSpans());
	added.texture = texture;
	added.spans.push_back(span);
}
#pragma code_seg()
