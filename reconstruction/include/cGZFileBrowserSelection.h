#ifndef SC4_CGZFILEBROWSERSELECTION_H
#define SC4_CGZFILEBROWSERSELECTION_H

#include <stddef.h>
#include "gzcom.h"

class cIGZString;

// What is selected in a file browser window (cIGZWinFileBrowser.h), filled by its slot 90 (0x009A00FC). The strings belong to the window.
// The class name is that of the sources; the member names are ours.
struct cGZFileBrowserSelection
{
	uint32_t type;           // 0: the parent directory, 1: a directory, 2: a file
	uint32_t filterValue;    // +0x04, of the filter that a file came through; else 0
	cIGZString *path;        // +0x08, directory and name
	cIGZString *directory;   // +0x0C
	cIGZString *name;        // +0x10
};

typedef char cGZFileBrowserSelection_size[sizeof(cGZFileBrowserSelection) == 0x14 ? 1 : -1];

#endif
