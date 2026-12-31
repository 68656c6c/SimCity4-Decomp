#ifndef SC4_CLIST158_H
#define SC4_CLIST158_H
// The name is ours; the original is a std::list.

#include "gzcom.h"

struct cDriveEntry;

struct cList158 { cList158(const cAllocTemp &a = cAllocTemp()); uint32_t a; ~cList158(); void PushBack(cDriveEntry *const &e);   /* 0x008F6E80 */ };   // ctor 0x0093F7EB

#endif
