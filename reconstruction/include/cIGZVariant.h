#ifndef SC4_CIGZVARIANT_H
#define SC4_CIGZVARIANT_H
// cIGZVariant (id 0x60FD4D2B): the interface of the framework's variant, a value with its type. GetVal copies the value out,
// SetVal copies one in, As returns the value where it is, Ref points at or refers to an array that belongs to somebody else.
// Names and order follow the public headers of gzcom-dll (LGPL 2.1, https://github.com/nsgomez/gzcom-dll) and the Mac build. Slots
// and bytes of arguments are checked against the vtable 0x00ACECD0 of cRZVariant. Where a name has more than one signature,
// the last one declared has the lowest slot.
#include <stddef.h>
#include "gzcom.h"

class cIGZString;

// The type of a value: one of the numbers, plus Array when there is more than one value.
struct tagRZVariant
{
	enum Type
	{
		Void = 0,
		Bool = 1,
		Uint8 = 2,
		Sint8 = 3,
		Uint16 = 4,
		Sint16 = 5,
		Uint32 = 6,
		Sint32 = 7,
		Uint64 = 8,
		Sint64 = 9,
		Float32 = 10,
		Float64 = 11,
		Char = 12,
		RZUnicodeChar = 13,
		RZChar = 14,
		VoidPtr = 15,
		IGZUnknown = 16,
		Array = 0x8000
	};
};

class cIGZVariant : public cIGZUnknown
{
public:
	virtual tagRZVariant::Type GetType() const = 0;   // slot 3
	virtual uint32_t GetCount() const = 0;   // slot 4
	virtual bool Erase() = 0;   // slot 5
	virtual bool CopyFrom(const cIGZVariant &src) = 0;   // slot 6
	virtual bool CreateCopy(cIGZVariant **dest) const = 0;   // slot 7
	virtual bool CanGetVal(tagRZVariant::Type valueType) const = 0;   // slot 8
	virtual bool GetValBool(bool &dest) const = 0;   // slot 10
	virtual bool GetValBool() const = 0;   // slot 9
	virtual void SetValBool(bool value) = 0;   // slot 11
	virtual bool GetValUint8(uint8_t &dest) const = 0;   // slot 13
	virtual uint8_t GetValUint8() const = 0;   // slot 12
	virtual void SetValUint8(uint8_t value) = 0;   // slot 14
	virtual bool GetValSint8(int8_t &dest) const = 0;   // slot 16
	virtual int8_t GetValSint8() const = 0;   // slot 15
	virtual void SetValSint8(int8_t value) = 0;   // slot 17
	virtual bool GetValUint16(uint16_t &dest) const = 0;   // slot 19
	virtual uint16_t GetValUint16() const = 0;   // slot 18
	virtual void SetValUint16(uint16_t value) = 0;   // slot 20
	virtual bool GetValSint16(int16_t &dest) const = 0;   // slot 22
	virtual int16_t GetValSint16() const = 0;   // slot 21
	virtual void SetValSint16(int16_t value) = 0;   // slot 23
	virtual bool GetValUint32(uint32_t &dest) const = 0;   // slot 25
	virtual uint32_t GetValUint32() const = 0;   // slot 24
	virtual void SetValUint32(uint32_t value) = 0;   // slot 26
	virtual bool GetValSint32(int32_t &dest) const = 0;   // slot 28
	virtual int32_t GetValSint32() const = 0;   // slot 27
	virtual void SetValSint32(int32_t value) = 0;   // slot 29
	virtual bool GetValUint64(uint64_t &dest) const = 0;   // slot 31
	virtual uint64_t GetValUint64() const = 0;   // slot 30
	virtual void SetValUint64(uint64_t value) = 0;   // slot 32
	virtual bool GetValSint64(int64_t &dest) const = 0;   // slot 34
	virtual int64_t GetValSint64() const = 0;   // slot 33
	virtual void SetValSint64(int64_t value) = 0;   // slot 35
	virtual bool GetValFloat32(float &dest) const = 0;   // slot 37
	virtual float GetValFloat32() const = 0;   // slot 36
	virtual void SetValFloat32(float value) = 0;   // slot 38
	virtual bool GetValFloat64(double &dest) const = 0;   // slot 40
	virtual double GetValFloat64() const = 0;   // slot 39
	virtual void SetValFloat64(double value) = 0;   // slot 41
	virtual bool GetValChar(char &dest) const = 0;   // slot 43
	virtual char GetValChar() const = 0;   // slot 42
	virtual void SetValChar(char value) = 0;   // slot 44
	virtual bool GetValRZUnicodeChar(wchar_t &dest) const = 0;   // slot 46
	virtual wchar_t GetValRZUnicodeChar() const = 0;   // slot 45
	virtual void SetValRZUnicodeChar(wchar_t value) = 0;   // slot 47
	virtual bool GetValRZChar(char &dest) const = 0;   // slot 49
	virtual char GetValRZChar() const = 0;   // slot 48
	virtual void SetValRZChar(char value) = 0;   // slot 50
	virtual bool GetValVoidPtr(void *&dest) const = 0;   // slot 52
	virtual void *GetValVoidPtr() const = 0;   // slot 51
	virtual void SetValVoidPtr(void *value) = 0;   // slot 53
	virtual bool CreateValString(cIGZString **dest) const = 0;   // slot 54
	virtual bool GetValString(cIGZString &dest) const = 0;   // slot 55
	virtual void SetValString(const cIGZString &src) = 0;   // slot 56
	virtual bool GetValVoid(void *dest, uint32_t &size) const = 0;   // slot 57
	virtual void SetValVoid(const void *src, uint32_t size) = 0;   // slot 58
	virtual bool GetValUnknown(uint32_t iid, void **dest) = 0;   // slot 60
	virtual cIGZUnknown *GetValUnknown() = 0;   // slot 59
	virtual void SetValUnknown(cIGZUnknown *src) = 0;   // slot 61
	virtual bool &AsBool() = 0;   // slot 63
	virtual bool AsBool() const = 0;   // slot 62
	virtual uint8_t &AsUint8() = 0;   // slot 65
	virtual uint8_t AsUint8() const = 0;   // slot 64
	virtual int8_t &AsSint8() = 0;   // slot 67
	virtual int8_t AsSint8() const = 0;   // slot 66
	virtual uint16_t &AsUint16() = 0;   // slot 69
	virtual uint16_t AsUint16() const = 0;   // slot 68
	virtual int16_t &AsSint16() = 0;   // slot 71
	virtual int16_t AsSint16() const = 0;   // slot 70
	virtual uint32_t &AsUint32() = 0;   // slot 73
	virtual uint32_t AsUint32() const = 0;   // slot 72
	virtual int32_t &AsSint32() = 0;   // slot 75
	virtual int32_t AsSint32() const = 0;   // slot 74
	virtual uint64_t &AsUint64() = 0;   // slot 77
	virtual uint64_t AsUint64() const = 0;   // slot 76
	virtual int64_t &AsSint64() = 0;   // slot 79
	virtual int64_t AsSint64() const = 0;   // slot 78
	virtual float &AsFloat32() = 0;   // slot 81
	virtual float AsFloat32() const = 0;   // slot 80
	virtual double &AsFloat64() = 0;   // slot 83
	virtual double AsFloat64() const = 0;   // slot 82
	virtual char &AsChar() = 0;   // slot 85
	virtual char AsChar() const = 0;   // slot 84
	virtual wchar_t &AsRZUnicodeChar() = 0;   // slot 87
	virtual wchar_t AsRZUnicodeChar() const = 0;   // slot 86
	virtual char &AsRZChar() = 0;   // slot 89
	virtual char AsRZChar() const = 0;   // slot 88
	virtual void *AsVoidPtr() = 0;   // slot 91
	virtual void *AsVoidPtr() const = 0;   // slot 90
	virtual bool *RefBool() const = 0;   // slot 93
	virtual void RefBool(const bool *values, uint32_t count) = 0;   // slot 92
	virtual uint8_t *RefUint8() const = 0;   // slot 95
	virtual void RefUint8(const uint8_t *values, uint32_t count) = 0;   // slot 94
	virtual int8_t *RefSint8() const = 0;   // slot 97
	virtual void RefSint8(const int8_t *values, uint32_t count) = 0;   // slot 96
	virtual uint16_t *RefUint16() const = 0;   // slot 99
	virtual void RefUint16(const uint16_t *values, uint32_t count) = 0;   // slot 98
	virtual int16_t *RefSint16() const = 0;   // slot 101
	virtual void RefSint16(const int16_t *values, uint32_t count) = 0;   // slot 100
	virtual uint32_t *RefUint32() const = 0;   // slot 103
	virtual void RefUint32(const uint32_t *values, uint32_t count) = 0;   // slot 102
	virtual int32_t *RefSint32() const = 0;   // slot 105
	virtual void RefSint32(const int32_t *values, uint32_t count) = 0;   // slot 104
	virtual uint64_t *RefUint64() const = 0;   // slot 107
	virtual void RefUint64(const uint64_t *values, uint32_t count) = 0;   // slot 106
	virtual int64_t *RefSint64() const = 0;   // slot 109
	virtual void RefSint64(const int64_t *values, uint32_t count) = 0;   // slot 108
	virtual float *RefFloat32() const = 0;   // slot 111
	virtual void RefFloat32(const float *values, uint32_t count) = 0;   // slot 110
	virtual double *RefFloat64() const = 0;   // slot 113
	virtual void RefFloat64(const double *values, uint32_t count) = 0;   // slot 112
	virtual char *RefChar() const = 0;   // slot 115
	virtual void RefChar(const char *values, uint32_t count) = 0;   // slot 114
	virtual wchar_t *RefRZUnicodeChar() const = 0;   // slot 117
	virtual void RefRZUnicodeChar(const wchar_t *values, uint32_t count) = 0;   // slot 116
	virtual char *RefRZChar() const = 0;   // slot 119
	virtual void RefRZChar(const char *values, uint32_t count) = 0;   // slot 118
	virtual void **RefVoidPtr() const = 0;   // slot 121
	virtual void RefVoidPtr(void *const *values, uint32_t count) = 0;   // slot 120
	virtual void *RefVoid() const = 0;   // slot 123
	virtual void RefVoid(const void *values, uint32_t count) = 0;   // slot 122
	virtual cIGZUnknown *RefIGZUnknown() const = 0;   // slot 126
	virtual bool RefIGZUnknown(uint32_t iid, void **out) = 0;   // slot 125
	virtual void RefIGZUnknown(cIGZUnknown *src) = 0;   // slot 124
	virtual ~cIGZVariant() {}   // slot 127
};

#endif
