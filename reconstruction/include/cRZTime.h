#ifndef SC4_CRZTIME_H
#define SC4_CRZTIME_H
// cRZTime, from src/o1/cGZDate/GZDate.cpp.
#include "gzcom.h"

class cRZTime
{
public:
	uint32_t Seconds() const;
	uint32_t mTime;
};

#endif
