// flags: o1
// @place 008FE861 ??_GcHtmlItem@@UAEPAXI@Z
// The HTML renderer's item classes (names inferred). cHTMLElement is the base of
// the layout tree (vtable 0x00ACD504): an item id, two flags and the area it
// occupies; the derived classes here own a few window objects each.
#include "gzcom.h"
#include "cRZRect.h"

// a window object; slot 28 is its (deleting) destructor
class cHtmlWin
{
public:
	virtual void S00(); virtual void S01(); virtual void S02(); virtual void S03();
	virtual void S04(); virtual void S05(); virtual void S06(); virtual void S07();
	virtual void S08(); virtual void S09(); virtual void S10(); virtual void S11();
	virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
	virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
	virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
	virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
	virtual ~cHtmlWin();
};

class cHTMLElement
{
public:
	cHTMLElement(int itemId);   // 0x0090847A
	virtual ~cHTMLElement() {}
	virtual void Slot1(int) {}
	virtual bool Slot2() { return false; }
	virtual void Slot3(int) {}
	virtual void Slot4() {}
	virtual void Slot5(int) {}
	virtual bool IsLeaf() { return false; }
	virtual int HitTest(cHTMLElement **hit, int x, int y);
	virtual void Slot8(int) {}
	virtual void Slot9(int) {}
	virtual void Slot10(int) {}

protected:
	int id;          // +0x04
	bool flag8;      // +0x08
	bool flag9;      // +0x09
	cRZRect area;    // +0x0C
};

// item with three owned windows (id 0x0B, vtable 0x00ACE1B4)
class cHtmlItem0B : public cHTMLElement
{
public:
	cHtmlItem0B();
	virtual ~cHtmlItem0B();
protected:
	cHtmlWin *win1C;
	bool flag20;
	cHtmlWin *win24;
	cHtmlWin *win28;
};

// item with three owned windows (id 0x21, vtable 0x00ACE1E0)
class cHtmlItem21 : public cHTMLElement
{
public:
	cHtmlItem21();
	virtual ~cHtmlItem21();
protected:
	cHtmlWin *win1C;
	cHtmlWin *win20;
	cHtmlWin *win24;
};

struct cHTMLDrawContext;

// what an image-like item lays out: its extent and its placement (vtable 0x00ACE15C, all pure)
class cHtmlExtent
{
public:
	virtual int GetValue() = 0;
	virtual void GetAscentDescent(int *above, int *below) = 0;
	virtual bool Fits(uint32_t limit, uint32_t *size, bool force) = 0;
	virtual bool Layout(cHTMLDrawContext *context) = 0;
	virtual bool vfn_0x10() = 0;
};

// receives the image an item shows (vtable 0x00ACE158, pure)
class cHtmlImageClient
{
public:
	virtual int SetOwner(void *newOwner) = 0;
};

// the image shown and its size
struct sHtmlImageInfo
{
	sHtmlImageInfo() : owner(0), image(0), width(0), height(0) {}
	void *owner;
	void *image;
	int width;
	int height;
};

// image item (id 3, vtables 0x00ACE188, 0x00ACE174 at +0x1C and 0x00ACE170 at +0x20)
class cHtmlItemImage : public cHTMLElement, public cHtmlExtent, public cHtmlImageClient, public sHtmlImageInfo
{
public:
	cHtmlItemImage();
	virtual ~cHtmlItemImage();
	virtual void Slot3(int);
	virtual void Slot5(int);
	virtual int GetValue();
	virtual void GetAscentDescent(int *above, int *below);
	virtual bool Fits(uint32_t limit, uint32_t *size, bool force);
	virtual bool Layout(cHTMLDrawContext *context);
	virtual bool vfn_0x10();
	virtual int SetOwner(void *newOwner);

protected:
	int align;       // +0x34
};

#pragma code_seg(".text$0090834F")
cHtmlItem0B::~cHtmlItem0B()
{
	delete win1C;
	delete win24;
	delete win28;
}

#pragma code_seg(".text$0090838A")
cHtmlItem21::~cHtmlItem21()
{
	delete win1C;
	delete win20;
	delete win24;
}

#pragma code_seg(".text$0090847A")
cHTMLElement::cHTMLElement(int itemId) : id(itemId), flag8(false), flag9(false), area(0, 0, 0, 0)
{
}

#pragma code_seg(".text$009084D6")
int cHTMLElement::HitTest(cHTMLElement **hit, int x, int y)
{
	if (area.Contains(x, y))
	{
		if (IsLeaf())
		{
			*hit = this;
			return 2;
		}
		return 1;
	}
	return 0;
}

#pragma code_seg(".text$0090850E")
cHtmlItemImage::cHtmlItemImage() : cHTMLElement(3), align(4)
{
}

#pragma code_seg(".text$0090856D")
cHtmlItem0B::cHtmlItem0B() : cHTMLElement(0x0B), win1C(0), flag20(true), win24(0)
{
}

#pragma code_seg(".text$009085A7")
cHtmlItem21::cHtmlItem21() : cHTMLElement(0x21), win1C(0), win20(0), win24(0)
{
}

#pragma code_seg()
