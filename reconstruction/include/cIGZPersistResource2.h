#ifndef SC4_CIGZPERSISTRESOURCE2_H
#define SC4_CIGZPERSISTRESOURCE2_H

#include "gzcom.h"

class cIGZPersistResource;
class cIGZPersistSerializableReferent;

class cIGZPersistResource2 : public cIGZUnknown
{
public:
	virtual void Slot3() = 0;
	virtual void Slot4() = 0;
	virtual void Slot5() = 0;
	virtual void Slot6() = 0;
	virtual void Slot7() = 0;
	virtual cIGZPersistResource *Resource() = 0;                                         // +0x20 (inferred)
	virtual void Slot9() = 0;
	virtual void Slot10() = 0;
	virtual uint32_t IndexOfObject(cIGZPersistSerializableReferent const *obj) = 0;      // +0x2C (inferred)
};

#endif
