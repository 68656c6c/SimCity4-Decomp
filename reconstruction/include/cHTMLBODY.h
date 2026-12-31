#ifndef SC4_CHTMLBODY_H
#define SC4_CHTMLBODY_H
// cHTMLBODY: the root element of a document (cHTMLDocument +0x14). Vtables 0x00ACE2C0, +0x28 0x00ACE2BC. Name and bases: Mac hierarchy.
// Fields by use: 0x008FB3F5 (window), 0x00907A47 (link colours). Constructor and destructor are still written with a private class
// in o1/cDocRaw/Html90_g.cpp.
#include "cHTMLContainerElement.h"
#include "cHTMLImageRequester.h"
#include "cRZColor.h"

class cIGZBuffer;

class cHTMLBODY : public cHTMLContainerElement, public cHTMLImageRequester
{
public:
	cHTMLBODY(int linkColor, int visitedLinkColor, int newUnknown38);   // 0x00908811
	virtual ~cHTMLBODY();                       // 0x00908856, deleting 0x00908978
	virtual bool SetImage(cIGZBuffer *image);   // 0x009081BB, sets backgroundImage

	cRZColor *backgroundColor;    // +0x2C, null if the document gives none; 0x008FB3F5 hands it to SetFillColor(cRZColor)
	int linkColor;                // +0x30
	int visitedLinkColor;         // +0x34
	uint32_t unknown38;
	cIGZBuffer *backgroundImage;  // +0x3C
	bool fixedBackground;         // +0x40, the image does not move with the text
};

#endif
