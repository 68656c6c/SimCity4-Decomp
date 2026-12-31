// flags: o1
// cRZVariant (vtable 0x00ACECD0): the framework's cIGZVariant. The interface
// (and so the vtable order) is as in Scion, but the implementation is not:
// the value is a union at +4 with a 16-bit reference count and a 16-bit type
// (tagRZVariant::Type, 0x8000 = array) after it and the array element count
// at +0x10. The virtual SetVal methods forward to non-virtual setters.
// (The As... and const Ref... getters are identical code the linker shares
// with game classes; they and RefIGZUnknown_009167C5 are only declared here.)
#include <string.h>
#include "gzcom.h"
#include "cRZString.h"
#include "cRZVariant.h"

typedef void *tVoidPtr_009167C5;

#define DECL_VARIANT_TYPE_009167C5(name, type) \
	virtual bool GetVal ## name (type &dest) const = 0; \
	virtual type GetVal ## name () const = 0; \
	virtual void SetVal ## name (type value) = 0
#define DECL_VARIANT_RETURN_AS_009167C5(name, type) \
	virtual type &As ## name () = 0; \
	virtual type As ## name () const = 0
#define DECL_VARIANT_RETURN_AS_REF_009167C5(name, type) \
	virtual type *Ref ## name () const = 0; \
	virtual void Ref ## name (const type *values, uint32_t count) = 0

#undef DECL_VARIANT_TYPE
#undef DECL_VARIANT_RETURN_AS
#undef DECL_VARIANT_RETURN_AS_REF

#define DECL_VARIANT_TYPE_009167C5(name, type) \
	virtual bool GetVal ## name (type &dest) const; \
	virtual type GetVal ## name () const; \
	virtual void SetVal ## name (type value); \
	void Set ## name (type value)
#define DECL_VARIANT_RETURN_AS_009167C5(name, type) \
	virtual type &As ## name (); \
	virtual type As ## name () const
#define DECL_VARIANT_RETURN_AS_REF_009167C5(name, type) \
	virtual type *Ref ## name () const; \
	virtual void Ref ## name (const type *values, uint32_t count)

#pragma pack(push, 4)
#pragma pack(pop)

extern "C" int __cdecl isdigit(int c);
extern "C" int __cdecl isxdigit(int c);
uint64_t RZHexToUInt64_0090FD90_009167C5(const char *s);   // 0x0090FD90
int64_t RZStringToInt64_009167C5(const char *s);           // 0x0090FC6F
double RZStringToDouble_009167C5(const char *text);        // 0x00910991
unsigned long RZHexToULong_0090FCEF_009167C5(const char *s);   // 0x0090FCEF
void RZCopyToStd_009167C5(const cRZString *src, std::string *dst);   // 0x0090F31B
typedef std::basic_string<unsigned short, std::char_traits<unsigned short>, std::allocator<unsigned short> > tWString_009167C5;
void RZWidenString_009167C5(const cRZString *src, tWString_009167C5 *dst);    // 0x0090E953

static const uint32_t GZIID_cIGZString = 0x089B7DC8;

// How the string parsed: as an unsigned or a signed integer, or as a double.
enum { kParsedSigned = 1, kParsedUnsigned = 2, kParsedFloat = 3 };

#pragma code_seg(".text$009167C5")
bool cRZVariant::ConvertFromString(const cRZString &src, cRZVariant &dest)
{
	double floatValue = 0.0;
	uint64_t unsignedValue = 0;
	int64_t signedValue = 0;
	int parsed;

	if (src.size() == 1 && src.Find("t", 0, true) == 0)
		goto isTrue;
	if (src.size() == 1 && src.Find("f", 0, true) == 0)
		goto isFalse;
	if (src.size() == 4 && src.Find("true", 0, true) == 0)
	{
	isTrue:
		unsignedValue = 1;
		parsed = kParsedUnsigned;
	}
	else if (src.size() == 5 && src.Find("false", 0, true) == 0)
	{
	isFalse:
		unsignedValue = 0;
		parsed = kParsedUnsigned;
	}
	else if (src.size() >= 3 && isxdigit(src[2]) && src.Find("0x", 0, true) == 0)
	{
		unsignedValue = RZHexToUInt64_0090FD90_009167C5(src.c_str());
		parsed = kParsedUnsigned;
	}
	else
	{
		int length = src.size();
		bool sawDigit = false;
		bool sawExponent = false;
		bool sawMinus = false;
		bool sawExponentMinus = false;
		bool sawPoint = false;
		bool sawExponentPoint = false;
		for (int i = 0; i < length; i++)
		{
			if (isdigit(src[i]))
				sawDigit = true;
			if (src[i] == '.')
			{
				if (sawExponent)
				{
					if (sawExponentPoint)
						break;
					sawExponentPoint = true;
				}
				else
				{
					if (sawPoint)
						break;
					sawPoint = true;
				}
			}
			if (src[i] == '-')
			{
				if (sawExponent)
				{
					if (sawExponentMinus)
						break;
					sawExponentMinus = true;
				}
				else
				{
					if (sawMinus)
						break;
					sawMinus = true;
				}
			}
			if (src[i] == 'e' || src[i] == 'E')
			{
				if (!sawDigit || sawExponent)
					break;
				sawExponent = true;
			}
		}
		if (sawPoint || sawExponent)
		{
			parsed = kParsedFloat;
			floatValue = RZStringToDouble_009167C5(src.c_str());
		}
		else if (sawMinus)
		{
			parsed = kParsedSigned;
			signedValue = RZStringToInt64_009167C5(src.c_str());
		}
		else
		{
			parsed = kParsedUnsigned;
			unsignedValue = RZStringToInt64_009167C5(src.c_str());
		}
	}

	switch (dest.type)
	{
	case tagRZVariant::Bool:
	{
		if (parsed == kParsedUnsigned)
			dest.SetValBool(unsignedValue != 0);
		else if (parsed == kParsedSigned)
			dest.SetValBool(signedValue != 0);
		else
			dest.SetValBool(floatValue != 0.0);
		break;
	}
#define CONVERT_INT_009167C5(name, ctype) \
	case tagRZVariant::name: \
		if (parsed == kParsedUnsigned) \
			dest.SetVal ## name((ctype)unsignedValue); \
		else if (parsed == kParsedSigned) \
			dest.SetVal ## name((ctype)signedValue); \
		else \
			dest.SetVal ## name((ctype)floatValue); \
		break
	CONVERT_INT_009167C5(Uint8, uint8_t);
	CONVERT_INT_009167C5(Sint8, int8_t);
	CONVERT_INT_009167C5(Uint16, uint16_t);
	CONVERT_INT_009167C5(Sint16, int16_t);
	CONVERT_INT_009167C5(Uint32, uint32_t);
	CONVERT_INT_009167C5(Sint32, int32_t);
	CONVERT_INT_009167C5(Uint64, uint64_t);
	CONVERT_INT_009167C5(Sint64, int64_t);
	CONVERT_INT_009167C5(Float32, float);
	CONVERT_INT_009167C5(Float64, double);
#undef CONVERT_INT
	case tagRZVariant::Char:
		dest.SetValChar(0);
		break;
	case tagRZVariant::RZUnicodeChar:
		dest.SetValRZUnicodeChar(0);
		break;
	case tagRZVariant::RZChar:
		dest.SetValRZChar(0);
		break;
	case tagRZVariant::VoidPtr:
		dest.data.u32 = RZHexToULong_0090FCEF_009167C5(src.c_str());
		break;
	case tagRZVariant::IGZUnknown:
	{
		cIGZUnknown *object = dest.data.unk;
		cIGZString *string = NULL;
		if (object && object->QueryInterface(GZIID_cIGZString, (void **)&string))
			*string = src;
		else
			dest.data.u32 = RZHexToULong_0090FCEF_009167C5(src.c_str());
		if (string)
			string->Release();
		break;
	}
	case tagRZVariant::Array | tagRZVariant::Bool:
		dest.SetValBool(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Uint8:
		dest.SetValUint8(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Sint8:
		dest.SetValSint8(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Uint16:
		dest.SetValUint16(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Sint16:
		dest.SetValSint16(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Uint32:
		dest.SetValUint32(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Sint32:
		dest.SetValSint32(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Uint64:
		dest.SetValUint64(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Sint64:
		dest.SetValSint64(0);
		break;
	case tagRZVariant::Array | tagRZVariant::Float32:
		dest.SetValFloat32(0.0f);
		break;
	case tagRZVariant::Array | tagRZVariant::Float64:
		dest.SetValFloat64(0.0);
		break;
	case tagRZVariant::Array | tagRZVariant::Char:
	{
		std::string narrow;
		RZCopyToStd_009167C5(&src, &narrow);
		dest.RefChar(narrow.data(), narrow.size());
		break;
	}
	case tagRZVariant::Array | tagRZVariant::RZUnicodeChar:
	{
		tWString_009167C5 wide;
		RZWidenString_009167C5(&src, &wide);
		dest.RefRZUnicodeChar(wide.data(), wide.size());
		break;
	}
	case tagRZVariant::Array | tagRZVariant::RZChar:
		dest.RefRZChar(src.data(), src.size());
		break;
	case tagRZVariant::Array | tagRZVariant::VoidPtr:
		dest.SetValVoidPtr(0);
		break;
	case tagRZVariant::Array | tagRZVariant::IGZUnknown:
		dest.SetValUnknown(0);
		break;
	default:
		dest.SetValSint32(0);
		return false;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.5
