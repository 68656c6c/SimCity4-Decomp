#ifndef SC4_CBROWSERENTRYB_H
#define SC4_CBROWSERENTRYB_H
// cBrowserEntryB, from src/o1/cBrowserEntryB/GZWinFileBrowserEntries.cpp.
#include "gzcom.h"
#include "cBrowserStringM.h"
#include "cBrowserString.h"

struct cBrowserEntryB
{
	cBrowserEntryB();    // 0x009A1F3C
	~cBrowserEntryB();   // 0x009A1F5B
	uint32_t a, b;
	cBrowserString s1;   // +0x8
	cBrowserString s2;   // +0x1C
	cBrowserString s3;   // +0x30
};

#endif
