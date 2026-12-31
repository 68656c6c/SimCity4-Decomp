#ifndef SC4_CHTMLDRAWCONTEXT_H
#define SC4_CHTMLDRAWCONTEXT_H

#include <list>
#include <vector>
#include "cRZRect.h"
#include "sLineEntry.h"
#include "sYEntry.h"

class cHtmlCell;

// Its name in the 64-bit Mac edition (names/mac64_pairs.tsv): cHTMLDrawContext.
struct cHTMLDrawContext
{
	void DocumentRectToScreenRect(const cRZRect *in, cRZRect *out);      // 0x008FDEEC
	bool Test(const cRZRect *area, bool flag);           // 0x008FDF3C
	void ScreenRectToDocumentRect(const cRZRect *in, cRZRect *out);     // 0x008FDF8C
	void InitForFreshPainting();                                        // 0x008FDE62
	void ToOrigin(int x, int y, int *ox, int *oy);      // 0x008FDE3F
	bool F8FE00E();                                     // 0x008FE00E
	bool F8FE029();                                     // 0x008FE029
	bool F8FE044(int *width);                           // 0x008FE044
	void Op116(int dy);                                 // 0x008FE116
	void Op183();                                       // 0x008FE183
	void F8FE19F();                                     // 0x008FE19F
	cHTMLDrawContext();                                         // 0x008FE2C6
	~cHTMLDrawContext();                                        // 0x008FB68A
	void F8FE492(cHtmlCell *c);                         // 0x008FE492
	void Op515(int v, int limit);                       // 0x008FE515
	void Op54E(int v, int limit);                       // 0x008FE54E
	void Op579(int v);                                  // 0x008FE579
	void RenderLineElements(bool force);                             // 0x008FE1BB

	int pad00;
	int pad04;
	int pad08;
	cRZRect r0;               // +0x0C
	cRZRect r1;               // +0x1C
	int f2c;
	int f30;
	int f34;                  // +0x34 (cursorX)
	int cursorY;              // +0x38
	int f3c;
	int f40;
	int f44;
	int f48;
	std::list<cHtmlCell *> cells;   // +0x4C
	std::vector<sLineEntry> v50;    // +0x50
	std::vector<sYEntry> v5c;       // +0x5C
};

#endif
