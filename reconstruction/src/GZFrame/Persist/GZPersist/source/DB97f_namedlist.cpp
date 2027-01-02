// flags: o1
// A named list holder (inferred): a cRZString copy at +0 and a list header at
// +0x14. Constructor 0x0097A6AC copies the string (0x00408BE0) and builds the
// list (ctor 0x0093F7EB, allocator temporary).
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct f104ListAlloc
{
	f104ListAlloc() {}
};

struct f104List
{
	f104List(const f104ListAlloc &a);   // 0x0093F7EB
	uint32_t *header;
};

struct f104NameList
{
	f104NameList(const cRZString &src);   // 0x0097A6AC
	cRZString name;
	f104List items;
};

#pragma code_seg(".text$0097A6AC")
f104NameList::f104NameList(const cRZString &src)
	: name(src), items(f104ListAlloc())
{
}

#pragma code_seg()
