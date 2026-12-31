#ifndef SC4_CBROWSERSTRING_H
#define SC4_CBROWSERSTRING_H

#include "cRZString.h"

// The bytes of a cRZString that its users construct and destroy by hand; where they can hold a cRZString itself, use that.
struct cBrowserString
{
	uint8_t data[0x14];
	void Construct();   // 0x00578390
	void Destroy() { reinterpret_cast<cRZString *>(this)->cRZString::~cRZString(); }
	std::string &Str() { return *reinterpret_cast<std::string *>(data + 4); }
};

#endif
