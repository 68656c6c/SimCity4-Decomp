//@@block 005A0D40
#include <vector>
#include <map>
#include <string>
#include "gzcom.h"
// codegen-only: the string copy constructor, kept out of line like the
// original's copy at 0x408A20 (written after its code, not byte-verified here)
namespace std
{
	template <> inline __declspec(noinline)
	basic_string<char, char_traits<char>, allocator<char> >::basic_string(const basic_string<char, char_traits<char>, allocator<char> > &source)
		: _String_base<char, allocator<char> >(source.get_allocator())
	{
		_M_range_initialize(source._M_start, source._M_finish);
	}
}
#include "cRZString.h"

typedef std::vector<cRZString> ArgumentList_005A0D40_005A0D40;
typedef std::vector<unsigned long> ArgumentIndices_005A0D40_005A0D40;

struct cParseError_005A0D40_005A0D40                                    // vptr, code, cRZString
{
	char data[0x1c];
	cParseError_005A0D40_005A0D40(const char *format, ...);             // 0x67A250
};
__declspec(noreturn) void __stdcall ThrowException_005A0D40_005A0D40(void *object, const void *throwInfo);   // 0x9EF84F
extern const char gParseErrorThrowInfo_005A0D40_005A0D40[];             // 0xB024F4

void GetArguments_005A0D40_005A0D40(ArgumentIndices_005A0D40_005A0D40 *out, ArgumentList_005A0D40_005A0D40 *arguments, uint32_t count);                                // 0x67A660
bool FindSwitch_005A0D40_005A0D40(ArgumentIndices_005A0D40_005A0D40 *out, ArgumentList_005A0D40_005A0D40 *arguments, const char *name, uint32_t minimumCount);         // 0x67A7D0
uint32_t ParseHex_005A0D40_005A0D40(const cRZString &text);             // 0x67BC70
int ParseInt_005A0D40_005A0D40(const cRZString &text);                  // 0x67BC00

extern ArgumentIndices_005A0D40_005A0D40 gIndices_005A0D40_005A0D40;                      // 0xB22D2C

struct tPartA_005A0D40_005A0D40 { int first, last, end; ~tPartA_005A0D40_005A0D40(); };   // 0x58A630
struct tPartB_005A0D40_005A0D40 { int first, last, end; ~tPartB_005A0D40_005A0D40(); };   // 0x58A420
struct cEffectDescription_005A0D40_005A0D40
{
	uint32_t flags;
	int priority;
	tPartA_005A0D40_005A0D40 partsA;                                    // +0x08
	tPartB_005A0D40_005A0D40 partsB;                                    // +0x14
	uint32_t startMessage[3];                         // +0x20
	std::string s0x2c;

	cEffectDescription_005A0D40_005A0D40();                             // 0x58A930
	cEffectDescription_005A0D40_005A0D40 &operator=(const cEffectDescription_005A0D40_005A0D40 &other);   // 0x58B4A0
};

struct tEffectOverride_005A0D40_005A0D40 { int priority; std::string name; bool used; };
typedef std::map<std::string, tEffectOverride_005A0D40_005A0D40> OverrideMap_005A0D40_005A0D40;

struct cParserBaseA_005A0D40_005A0D40 { int a; };
struct cParserBaseB_005A0D40_005A0D40 { int b; };
struct cSC4EffectsParser_005A0D40_005A0D40 : public virtual cParserBaseA_005A0D40_005A0D40, public virtual cParserBaseB_005A0D40_005A0D40
{
	virtual void vfn_0x00_005A0D40_005A0D40();
	char pad_0x08[0x430 - 0x08];
	cRZString effectName;                             // +0x430
	cEffectDescription_005A0D40_005A0D40 description;                   // +0x444
	char pad_0x47c[0x4a0 - 0x47c];
	int i0x4a0, i0x4a4, i0x4a8;
	bool b0x4ac;
	char pad_0x4ad[3];
	OverrideMap_005A0D40_005A0D40 overrides;                            // +0x4b0
};

struct cGroupEffectCommand_005A0D40_005A0D40
{
	virtual void vfn_0x00_005A0D40_005A0D40();
	virtual void vfn_0x04_005A0D40_005A0D40();
	virtual void vfn_0x08_005A0D40_005A0D40();
	virtual void vfn_0x0c_005A0D40_005A0D40(cParserBaseB_005A0D40_005A0D40 &parser);
	virtual void vfn_0x10_005A0D40_005A0D40();
	virtual void Parse(ArgumentList_005A0D40_005A0D40 *arguments, cSC4EffectsParser_005A0D40_005A0D40 *parser);
};

inline int ParseInt_005A0D40_005A0D40(const cRZString &text, int minimum, int maximum)
{
	int value = ParseInt_005A0D40_005A0D40(text);
	if (value < minimum || value > maximum)
	{
		cParseError_005A0D40_005A0D40 error("argument out of range: expecting [%d..%d], got %d", minimum, maximum, value);
		ThrowException_005A0D40_005A0D40(&error, gParseErrorThrowInfo_005A0D40_005A0D40);
	}
	return value;
}

#pragma code_seg(".text$005A0D40")
void cGroupEffectCommand_005A0D40_005A0D40::Parse(ArgumentList_005A0D40_005A0D40 *arguments, cSC4EffectsParser_005A0D40_005A0D40 *parser)
{
	if (parser->effectName != "")
	{
		cParseError_005A0D40_005A0D40 error("Can't nest effects! (Perhaps you meant visualEffect?)");
		ThrowException_005A0D40_005A0D40(&error, gParseErrorThrowInfo_005A0D40_005A0D40);
	}
	GetArguments_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, 1);
	parser->effectName = (*arguments)[gIndices_005A0D40_005A0D40[0]];
	cEffectDescription_005A0D40_005A0D40 &description = parser->description;
	description = cEffectDescription_005A0D40_005A0D40();
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "viewRelative", 0))
		description.flags |= 1;
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "noAutoStop", 0))
		description.flags |= 2;
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "rigid", 0))
		description.flags |= 8;
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "ignoreOrientation", 0))
		description.flags |= 0x40;
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "hardStop", 0))
		description.flags |= 4;
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "noPropagate", 0))
		description.flags |= 0x10;
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "applyCursor", 0))
		description.flags |= 0x20;
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "noLODStop", 0))
		description.flags |= 0x80;
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "startMessage", 1))
	{
		for (uint32_t i = 0; i < 3 && i < gIndices_005A0D40_005A0D40.size(); ++i)
			parser->description.startMessage[i] = ParseHex_005A0D40_005A0D40((*arguments)[gIndices_005A0D40_005A0D40[i]]);
	}
	if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "manualRestart", 0))
		description.flags |= 0x100;

	OverrideMap_005A0D40_005A0D40::iterator found = parser->overrides.find(parser->effectName);
	if (found != parser->overrides.end())
	{
		tEffectOverride_005A0D40_005A0D40 &entry = (*found).second;
		parser->description.priority = entry.priority;
		if (!entry.name.empty())
			parser->effectName = entry.name;
		entry.used = true;
	}
	else if (FindSwitch_005A0D40_005A0D40(&gIndices_005A0D40_005A0D40, arguments, "priority", 1))
	{
		parser->description.priority = ParseInt_005A0D40_005A0D40((*arguments)[gIndices_005A0D40_005A0D40[0]], 1, 5);
	}
	parser->i0x4a0 = 0;
	parser->i0x4a4 = 0;
	parser->b0x4ac = false;
	vfn_0x0c_005A0D40_005A0D40(*parser);
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// submitted: ploppable-llama; model claude-opus-5-5
