#ifndef SC4_CIGZPERSISTSERIALIZABLEREFERENT_H
#define SC4_CIGZPERSISTSERIALIZABLEREFERENT_H

#include "cIGZPersistSerializable2.h"

class cIGZPersistResource2;

class cIGZPersistSerializableReferent : public cIGZPersistSerializable2
{
public:
	virtual cIGZPersistResource2 *Resource() const = 0;   // (inferred)
};

#endif
