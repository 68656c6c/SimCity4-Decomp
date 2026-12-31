#ifndef SC4_CIPROPMAP_H
#define SC4_CIPROPMAP_H

#include "gzcom.h"
#include "cSndValue.h"

// A set of properties by key (the Mac build's cIGZPropertySetT). Two kinds of key are in
// use: a sound object passes a copy of the id (a signed key), a track passes the id itself.
template <class Key> class cIGZPropertySetT : public cIGZUnknown
{
public:
	virtual bool Insert(const Key &key, const cSndValue &value) = 0;          // +0x0C
	virtual bool Remove(const Key &key) = 0;                                  // +0x10
	virtual void Clear() = 0;                                                // +0x14
	virtual bool First(Key *key, cSndUint32Value **entry) = 0;                // +0x18
	virtual bool Next(Key *key, cSndUint32Value **entry) = 0;                 // +0x1C
	virtual bool Find(const uint32_t &key, cSndValue &value) = 0;             // +0x20
	virtual bool Contains(const uint32_t &key) = 0;                           // +0x24
};

// the properties of a sound object
class cIPropMap : public cIGZPropertySetT<int32_t> {};

// the registers of a track
class cITrackPropMap : public cIGZPropertySetT<uint32_t> {};

#endif
