#ifndef SC4_CIGZOSTREAM_H
#define SC4_CIGZOSTREAM_H
// cIGZOStream: writes values to a file, a database record or nowhere, 21 slots. Names and order: gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll),
// work/gx/classtables/interfaces.tsv; the Mac symbols of the methods of cRZOStream (vtable 0x00AD1818) and cRZNullOStream (0x00AD18D8) agree in name and arguments.
// The program differs from gzcom-dll in the results of slots 18 to 20, see there; GetError is const in the Mac symbols.
#include "gzcom.h"

class cIGZSerializable;
class cIGZString;
class cIGZVariant;

class cIGZOStream : public cIGZUnknown
{
public:
	virtual void Flush() = 0;   // slot 3
	virtual bool SetSint8(int8_t value) = 0;
	virtual bool SetUint8(uint8_t value) = 0;   // slot 5
	virtual bool SetSint16(int16_t value) = 0;
	virtual bool SetUint16(uint16_t value) = 0;
	virtual bool SetSint32(int32_t value) = 0;
	virtual bool SetUint32(uint32_t value) = 0;
	virtual bool SetSint64(int64_t value) = 0;   // slot 10
	virtual bool SetUint64(uint64_t value) = 0;
	virtual bool SetFloat32(float value) = 0;
	virtual bool SetFloat64(double value) = 0;
	virtual bool SetRZCharStr(const char *str) = 0;
	virtual bool SetGZStr(const cIGZString &str) = 0;   // slot 15
	virtual bool SetGZSerializable(const cIGZSerializable &object) = 0;
	virtual bool SetVoid(const void *data, uint32_t size) = 0;
	virtual bool GetError() const = 0;   // slot 18; bool: the methods set al only (0x0092B9EE, 0x00949ADE) or a whole 0 or 1 (0x005D16B0)
	virtual void SetUserData(cIGZVariant *data) = 0;   // slot 19; void: 0x005D1B80 sets no result, 0x0092B9BB leaves that of the pointer assignment 0x005447B0
	virtual cIGZVariant *GetUserData() = 0;   // slot 20, the last; returns what SetUserData stored (0x0040CE60, 0x009CEDE1)
};

#endif
