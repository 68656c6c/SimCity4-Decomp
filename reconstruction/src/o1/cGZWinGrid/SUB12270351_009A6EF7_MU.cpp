// flags: o1
// cGZWinGrid_009A6EF7::SetScrollBarImageVertical and SetScrollBarImageHorizontal (class tables): keep the image
// and its rectangle and hand them to the scroll bar if there is one (an empty rectangle = the whole image).
#include "models/GZWinCore.h"

// (the class tables call the image a cIGZBuffer; that name is taken by GZWinCore.h, without slot 12)
class cIGZScrollImage_009A6EF7 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_009A6EF7() = 0; virtual void vfn_0x10_009A6EF7() = 0; virtual void vfn_0x14_009A6EF7() = 0; virtual void vfn_0x18_009A6EF7() = 0;
	virtual void vfn_0x1c_009A6EF7() = 0; virtual void vfn_0x20_009A6EF7() = 0; virtual void vfn_0x24_009A6EF7() = 0; virtual void vfn_0x28_009A6EF7() = 0;
	virtual void vfn_0x2c_009A6EF7() = 0;
	virtual const cRZRect &GetRect() = 0;   // +0x30
};

class cIGZWinScrollBar_009A6EF7 : public cIGZUnknown
{
public:
	virtual void vfn_0x0c_009A6EF7() = 0; virtual void vfn_0x10_009A6EF7() = 0; virtual void vfn_0x14_009A6EF7() = 0; virtual void vfn_0x18_009A6EF7() = 0;
	virtual void vfn_0x1c_009A6EF7() = 0; virtual void vfn_0x20_009A6EF7() = 0; virtual void vfn_0x24_009A6EF7() = 0; virtual void vfn_0x28_009A6EF7() = 0;
	virtual void vfn_0x2c_009A6EF7() = 0; virtual void vfn_0x30_009A6EF7() = 0; virtual void vfn_0x34_009A6EF7() = 0; virtual void vfn_0x38_009A6EF7() = 0;
	virtual void vfn_0x3c_009A6EF7() = 0; virtual void vfn_0x40_009A6EF7() = 0;
	virtual bool SetImage(const cRZRect &source, cIGZScrollImage_009A6EF7 *image, bool redraw) = 0;   // +0x44 (name inferred)
};

// (the emptiness test is a member of the rectangle class, 0x007C1870)
struct cScrollImageRect_009A6EF7 : public cRZRect
{
	// (visible body, as in the original: the scroll bar pointer is kept over the call)
	bool IsEmpty() const { return right <= left || bottom <= top; }
};

class cGZWinGrid_009A6EF7 : public cGZWin
{
public:
	virtual bool SetScrollBarImageVertical(cIGZScrollImage_009A6EF7 *image, const cRZRect &rect);     // TODO(layout): slot 136 of the interface
	virtual bool SetScrollBarImageHorizontal(cIGZScrollImage_009A6EF7 *image, const cRZRect &rect);   // TODO(layout): slot 137 of the interface

private:
	char pad_0xd8[0x26c - 0xd8];
	cIGZWinScrollBar_009A6EF7 * scrollBarV;    // +0x26c
	cIGZWinScrollBar_009A6EF7 * scrollBarH;    // +0x270
	cIGZScrollImage_009A6EF7 *scrollImageV;   // +0x274
	cIGZScrollImage_009A6EF7 *scrollImageH;   // +0x278
	cScrollImageRect_009A6EF7 scrollRectV;             // +0x27c
	cScrollImageRect_009A6EF7 scrollRectH;             // +0x28c
};

#pragma code_seg(".text$009A6EF7")
bool cGZWinGrid_009A6EF7::SetScrollBarImageVertical(cIGZScrollImage_009A6EF7 *image, const cRZRect &rect)
{
	if (image)
		image->AddRef();
	if (scrollImageV)
		scrollImageV->Release();
	scrollImageV = image;
	if (image && scrollBarV)
	{
		if (scrollRectV.IsEmpty())
			scrollBarV->SetImage(image->GetRect(), image, false);
		else
			scrollBarV->SetImage(scrollRectV, image, false);
	}
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$009A6F67")
bool cGZWinGrid_009A6EF7::SetScrollBarImageHorizontal(cIGZScrollImage_009A6EF7 *image, const cRZRect &rect)
{
	if (image)
		image->AddRef();
	if (scrollImageH)
		scrollImageH->Release();
	scrollImageH = image;
	if (image && scrollBarH)
	{
		if (scrollRectH.IsEmpty())
			scrollBarH->SetImage(image->GetRect(), image, false);
		else
			scrollBarH->SetImage(scrollRectH, image, false);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
