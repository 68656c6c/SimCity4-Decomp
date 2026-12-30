// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#pragma intrinsic(memcmp, strlen)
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
struct tStringHash_00643330_00643330
{
	size_t operator()(const cRZString &) const { return 0; }
};
struct tStringEqual_00643330_00643330
{
	bool operator()(const cRZString &a, const cRZString &b) const { return static_cast<const std::string &>(a) == static_cast<const std::string &>(b); }
};
struct cBridgeSpec_00643330_00643330
{
	std::vector<int> field_0x00;
	std::vector<int> field_0x0c;
};
typedef std::hash_map<cRZString, cBridgeSpec_00643330_00643330, tStringHash_00643330_00643330, tStringEqual_00643330_00643330> cNamedSpecMap_00643330_00643330;

struct cBridgeRecord_00643330_00643330
{
	int mID;
	char pad_0x04[0x174];
};

// The parser's stack of named specializations.
struct cNamedSpecStack_00643330_00643330 : public std::list<cNamedSpecMap_00643330_00643330>
{
	__forceinline void PopBack()
	{
		_Node *node = (_Node *)_M_node._M_data->_M_prev;
		std::_List_node_base *next = node->_M_next;
		std::_List_node_base *prev = node->_M_prev;
		prev->_M_next = next;
		next->_M_prev = prev;
		std::_Destroy(&node->_M_data);
		_M_node.deallocate(node, 1);
	}
};
class cBridgeSpecializationParser_00643330_00643330
{
public:
	virtual ~cBridgeSpecializationParser_00643330_00643330();

private:
	enum { kTokenNone = 0, kTokenInteger = 0x100, kTokenIdentifier = 0x102 };

	void SkipSpace_00643330_00643330();                                         // 0x642150
	int NextToken_00643330_00643330();                                          // 0x63DDF0
	bool ParseSection_00643330_00643330(cBridgeRecord_00643330_00643330 *bridge, cBridgeSpec_00643330_00643330 &spec);   // 0x63EA50
	bool ParseLength_00643330_00643330(cBridgeRecord_00643330_00643330 *bridge);         // 0x641310
	__forceinline bool TokenIs_00643330(const char *text) const
	{
		size_t length = strlen(text);
		return (size_t)(mToken.end() - mToken.begin()) == length && memcmp(mToken.begin(), text, length) == 0;
	}

	bool ParseBridge_00643330();                                       // 0x643330

	const char *mText;                 // +0x04
	const char *mCurrent;              // +0x08
	const char *mEnd;                  // +0x0c
	int mPushedBack;                   // +0x10
	std::string mToken;                // +0x14
	unsigned int mIntegerValue;        // +0x20
	float mFloatValue;                 // +0x24
	std::vector<cBridgeRecord_00643330_00643330> *mBridges;   // +0x28
	cNamedSpecStack_00643330_00643330 mNamedSpecs;   // +0x2c
};

#pragma code_seg(".text$00643330")
bool cBridgeSpecializationParser_00643330_00643330::ParseBridge_00643330()
{
	if (NextToken_00643330_00643330() != kTokenInteger)
		return false;
	if (NextToken_00643330_00643330() != kTokenNone)
		return false;
	cBridgeRecord_00643330_00643330 *bridge = mBridges->begin();
	cBridgeRecord_00643330_00643330 *last = mBridges->end();
	int id = mIntegerValue;
	for (; bridge != last; ++bridge)
		if (bridge->mID == id)
			break;
	if (bridge == last)
		return false;
	SkipSpace_00643330_00643330();
	while (mCurrent < mEnd)
	{
		int token = NextToken_00643330_00643330();
		if (token == kTokenNone)
			continue;
		if (token != kTokenIdentifier)
			return false;
		if (mToken == "section")
		{
			if (NextToken_00643330_00643330() != kTokenIdentifier)
				return false;
			cBridgeSpec_00643330_00643330 &spec = mNamedSpecs.back()[mToken];
			if (!ParseSection_00643330_00643330(0, spec))
				return false;
		}
		else if (mToken == "length")
		{
			if (!ParseLength_00643330_00643330(bridge))
				return false;
		}
		else if (TokenIs_00643330("end"))
		{
			if (NextToken_00643330_00643330() == kTokenNone)
				break;
			return false;
		}
		else
			return false;
	}
	mNamedSpecs.PopBack();
	return true;
}
#pragma code_seg()

// submitted: alfrothull; model claude-opus-5-6
