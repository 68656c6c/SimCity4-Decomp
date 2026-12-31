// flags: o1
// Container classes derived from cHTMLContainerElement (vtable 0x00ACD5E8); names
// inferred from their layout item ids. Their constructors call the container
// constructor (0x008FECBD) with the item id.
#include <vector>
#include "gzcom.h"
#include "cRZRect.h"
#include "cHTMLDrawContext.h"
#include "cHTMLElement.h"
#include "cHTMLContainerElement.h"
#include "cHTMLAnchor.h"

// item id 0x10 (vtable 0x00ACE264)
class cHtmlItem10 : public cHTMLContainerElement
{
public:
	cHtmlItem10();
	virtual void Slot3(cHTMLDrawContext *ctx);
	virtual void Slot4();
	virtual void Slot5(cHTMLDrawContext *ctx);
protected:
	void *ptr28;
	int count2C;
	uint8_t pad30[8];
	bool flag38;
	bool flag39;
};

// item id 0x0E (vtable 0x00ACE238): per-line tables
class cHtmlItem0E : public cHTMLContainerElement
{
public:
	cHtmlItem0E();
	virtual void Slot3(cHTMLDrawContext *ctx);
	virtual void Slot5(cHTMLDrawContext *ctx);
protected:
	void *ptr28;
	int count2C;
	int pad30;
	int count34;
	int pad38;
	int count3C;
	uint8_t pad40[8];
	bool flag48;
	std::vector<int> lines[3];   // +0x4C
	std::vector<int> listA;      // +0x70
	std::vector<int> listB;      // +0x7C
	std::vector<int> listC;      // +0x88
};

// item with a data pointer (vtable 0x00ACE20C): lays out a line
class cHtmlItemLine : public cHTMLContainerElement
{
public:
	cHtmlItemLine(int itemId, void *data);
	virtual void Slot3(cHTMLDrawContext *ctx);
	virtual void Slot5(cHTMLDrawContext *ctx);
protected:
	void *data28;
};

#pragma code_seg(".text$00908704")
cHtmlItemLine::cHtmlItemLine(int itemId, void *data) : cHTMLContainerElement(itemId), data28(data)
{
}

#pragma code_seg(".text$00908723")
cHtmlItem0E::cHtmlItem0E() : cHTMLContainerElement(0x0E), ptr28(0), flag48(false)
{
	count2C = 2;
	count34 = 2;
	count3C = 2;
}

#pragma code_seg(".text$00908781")
cHtmlItem10::cHtmlItem10() : cHTMLContainerElement(0x10), ptr28(0), flag38(false), flag39(false), count2C(2)
{
}

#pragma code_seg(".text$009087A7")
cHTMLAnchor::cHTMLAnchor() : cHTMLContainerElement(4), href(0), fullURL(0), name(0)
{
}

#pragma code_seg(".text$009087C6")
bool cHTMLAnchor::IsLeaf()
{
	return href != 0 || fullURL != 0;
}

#pragma code_seg(".text$009087D6")
cHTMLAnchor::~cHTMLAnchor()
{
	delete href;
	delete fullURL;
	delete name;
}

#pragma code_seg()
