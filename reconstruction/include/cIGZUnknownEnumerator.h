#ifndef SC4_CIGZUNKNOWNENUMERATOR_H
#define SC4_CIGZUNKNOWNENUMERATOR_H

// cIGZUnknownEnumerator: what cIGZUnknownList::EnumElements() calls for each element.
#include "gzcom.h"

class cIGZUnknownEnumerator : public cIGZUnknown
{
public:
	virtual void Enumerate(cIGZUnknown *element, cIGZUnknown *context, uint32_t iid) = 0;
};

#endif
