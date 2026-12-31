#ifndef SC4_CIGZPERSISTSERIALIZABLEREFERENT_H
#define SC4_CIGZPERSISTSERIALIZABLEREFERENT_H

#include "cIGZPersistSerializable2.h"

class cIGZPersistResource2;

class cIGZPersistResource;

class cIGZPersistSerializableReferent : public cIGZPersistSerializable2
{
public:
	virtual cIGZPersistResource2 *Resource() const = 0;   // (inferred)
	virtual cIGZPersistResource *KeyHolder() = 0;          // +0x1C (inferred)
	virtual void Slot8() = 0;
	virtual void Slot9() = 0;
	virtual void Slot10() = 0;                             // +0x28
};

#endif
