// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include <hash_map>
#include "cRZString.h"
// codegen-only: bodiless trait, plain form tested (0.512). The game's string range constructor (0x00408420) copies
// char by char, not with memmove as this STLport configuration does, and is called out of line here.
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include "gzcom.h"

// As integrated 0x00640E10 (operator[] of the same map).
struct tStringHash_00643580
{
	size_t operator()(const cRZString &) const { return 0; }
};
struct tStringEqual_00643580
{
	bool operator()(const cRZString &a, const cRZString &b) const { return static_cast<const std::string &>(a) == static_cast<const std::string &>(b); }
};
struct cBridgeSpec_00643580
{
	std::vector<int> field_0x00;
	std::vector<int> field_0x0c;
};
typedef std::hash_map<cRZString, cBridgeSpec_00643580, tStringHash_00643580, tStringEqual_00643580> cNamedSpecMap_00643580;

struct cBridgeSpecSet_00643580;
class cBridgeSpecializationParser_00643580
{
public:
	virtual ~cBridgeSpecializationParser_00643580();
	bool Parse(const char *text, int length);

private:
	enum { kTokenNone = 0, kTokenIdentifier = 0x102 };

	void SkipSpace_00643580();                                         // 0x642150
	int NextToken_00643580();                                          // 0x63DDF0
	bool ParseBridgeSpecialization_00643580(cBridgeSpecSet_00643580 *set, cBridgeSpec_00643580 &spec);   // 0x63EA50
	bool ParseBridge_00643580();                                       // 0x643330

	const char *mText;                 // +0x04
	const char *mCurrent;              // +0x08
	const char *mEnd;                  // +0x0c
	int mPushedBack;                   // +0x10
	std::string mToken;                // +0x14
	unsigned int mIntegerValue;        // +0x20
	float mFloatValue;                 // +0x24
	int field_0x28;
	std::list<cNamedSpecMap_00643580> mNamedSpecs;     // +0x2c
};

#pragma code_seg(".text$00643580")
bool cBridgeSpecializationParser_00643580::Parse(const char *text, int length)
{
	mText = mCurrent = text;
	mEnd = text + length;
	SkipSpace_00643580();
	while (mCurrent < mEnd)
	{
		int token = NextToken_00643580();
		if (token == kTokenNone)
			continue;
		if (token != kTokenIdentifier)
			return false;
		if (mToken == "stop")
			break;
		if (mToken == "section")
		{
			if (NextToken_00643580() != kTokenIdentifier)
				return false;
			cBridgeSpec_00643580 &spec = mNamedSpecs.back()[mToken];
			if (!ParseBridgeSpecialization_00643580(0, spec))
				return false;
		}
		else if (mToken == "bridge")
		{
			if (!ParseBridge_00643580())
				return false;
		}
		else
			return false;
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
