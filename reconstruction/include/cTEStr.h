#ifndef SC4_CTESTR_H
#define SC4_CTESTR_H
// The name is ours; the original is std::string (0x00417A70 push_back, 0x0044D3A0 assign).

#include "gzcom.h"

// (std::string's layout in this build: three pointers; calls bound by address)
struct cTEStr
{
	void erase(uint32_t pos, uint32_t n);   // 0x004425C0
	cTEStr &insert(uint32_t pos, const cTEStr *s);   // 0x0044D330
	cTEStr &assign(const char *first, const char *last);   // 0x0044D3A0
	cTEStr &append(const char *p, uint32_t n);   // 0x004D8650
	void push_back(char c);   // 0x00417A70
	bool empty() const { return start == finish; }
	uint32_t size() const { return finish - start; }
	char *start, *finish, *endOfStorage;
};

#endif
