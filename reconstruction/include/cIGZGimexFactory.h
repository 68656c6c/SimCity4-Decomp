#ifndef SC4_CIGZGIMEXFACTORY_H
#define SC4_CIGZGIMEXFACTORY_H
// cIGZGimexFactory: 19 slots, reads and writes images. Names, arguments and order: the Mac build (work/gx/classtables).
// Each int32_t is a cGZBufferColorType::eColorType there.
// cl puts all overloads of a name where the first one stands, the last one declared first: each group is written in reverse.
#include "gzcom.h"
#include "SC4Rect.h"

class cGZPersistResourceKey;
class cIGZBuffer;
class cIGZFile;
class cIGZPersistDBSegment;
class cIGZPersistDBSerialRecord;
class cIGZString;

class cIGZGimexFactory : public cIGZUnknown
{
public:
	virtual bool LoadFromFile(const cIGZString &, cIGZBuffer *, int32_t) = 0;   // slot 5
	virtual bool LoadFromFile(const cIGZString &, cIGZBuffer **, int32_t) = 0;   // slot 4
	virtual bool LoadFromFile(cIGZFile *, uint32_t, cIGZBuffer *, int32_t) = 0;   // slot 3
	virtual bool SaveToFile(const cIGZString &, cIGZBuffer *, SC4Rect<int32_t> &, uint32_t) = 0;   // slot 9
	virtual bool SaveToFile(const cIGZString &, cIGZBuffer *, uint32_t) = 0;   // slot 8
	virtual bool SaveToFile(cIGZFile *, uint32_t, cIGZBuffer *, SC4Rect<int32_t> &, uint32_t) = 0;   // slot 7
	virtual bool SaveToFile(cIGZFile *, uint32_t, cIGZBuffer *, uint32_t) = 0;   // slot 6
	virtual bool CreateFromFile(cIGZFile *, uint32_t, cIGZBuffer **, int32_t) = 0;   // slot 10
	virtual bool LoadFromResource(cGZPersistResourceKey &, uint32_t, cIGZBuffer *, int32_t) = 0;
	virtual bool CreateFromResource(cGZPersistResourceKey &, uint32_t, cIGZBuffer **, int32_t) = 0;
	virtual bool LoadFromSerialRecord(cIGZPersistDBSerialRecord *, uint32_t, cIGZBuffer *, int32_t) = 0;
	virtual bool CreateFromSerialRecord(cIGZPersistDBSerialRecord *, uint32_t, cIGZBuffer **, int32_t) = 0;
	virtual bool SaveToResource(cGZPersistResourceKey &, cIGZPersistDBSegment *, uint32_t, cIGZBuffer *, SC4Rect<int32_t> &, uint32_t) = 0;   // slot 16
	virtual bool SaveToResource(cGZPersistResourceKey &, cIGZPersistDBSegment *, uint32_t, cIGZBuffer *, uint32_t) = 0;   // slot 15
	virtual bool SaveToSerialRecord(cIGZPersistDBSerialRecord *, uint32_t, cIGZBuffer *, SC4Rect<int32_t> &, uint32_t) = 0;   // slot 18
	virtual bool SaveToSerialRecord(cIGZPersistDBSerialRecord *, uint32_t, cIGZBuffer *, uint32_t) = 0;   // slot 17
};

#endif
