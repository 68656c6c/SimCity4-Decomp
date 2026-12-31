#ifndef SC4_CW16ALLOC_H
#define SC4_CW16ALLOC_H
// cW16Alloc, from src/o1/std/RZWString.cpp.
// The name is ours. It stands for the allocator of std::basic_string<unsigned short>.
#include "gzcom.h"

struct cW16Alloc { unsigned short *Allocate(unsigned n); };  // 0x0049CAF0 (`this` unused)

#endif
