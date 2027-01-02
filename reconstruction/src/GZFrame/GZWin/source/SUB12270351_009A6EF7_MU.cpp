// flags: o1
// cGZWinGrid::SetScrollBarImageVertical and SetScrollBarImageHorizontal: keep the image
// and hand it to the scroll bar if there is one (an empty rectangle = the whole image).
// The compiler saw the body of IsEmpty (0x007C1870): the pointer to the scroll bar is kept over the call.
#include "cGZWinGrid.h"
#include "cIGZBuffer.h"

#pragma code_seg(".text$009A6EF7")
bool cGZWinGrid::SetScrollBarImageVertical(cIGZBuffer *image, const cRZRect &area)
{
	if (image)
		image->AddRef();
	if (scrollImageV)
		scrollImageV->Release();
	scrollImageV = image;
	if (image && scrollBarV)
	{
		if (scrollImageAreaV.IsEmpty())
			scrollBarV->ImageSetup(*image->GetBufferArea(), image, false);
		else
			scrollBarV->ImageSetup(scrollImageAreaV, image, false);
	}
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$009A6F67")
bool cGZWinGrid::SetScrollBarImageHorizontal(cIGZBuffer *image, const cRZRect &area)
{
	if (image)
		image->AddRef();
	if (scrollImageH)
		scrollImageH->Release();
	scrollImageH = image;
	if (image && scrollBarH)
	{
		if (scrollImageAreaH.IsEmpty())
			scrollBarH->ImageSetup(*image->GetBufferArea(), image, false);
		else
			scrollBarH->ImageSetup(scrollImageAreaH, image, false);
	}
	return true;
}
#pragma code_seg()
