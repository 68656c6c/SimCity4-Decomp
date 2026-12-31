#include <map>
#include <vector>

#include <ctype.h>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct cParseError_005A1C50
{
	cParseError_005A1C50(const char *format, ...);   // 0x67A250
	int words[7];
};
__declspec(noreturn) void __stdcall ThrowException_005A1C50(void *object, const void *throwInfo);   // 0x9EF84F
extern const char gParseErrorThrowInfo_005A1C50[];   // 0xB024F4
typedef std::vector<cRZString> TokenVector_005A1C50;
typedef std::vector<unsigned long> IdVector_005A1C50;
// codegen-only: explicit specialisations declared without a body, because the original calls these instantiations out of line.
namespace std
{
template <> vector<unsigned long>::vector(const allocator<unsigned long> &allocator);                        // 0x45BB10
template <> unsigned long *vector<unsigned long>::erase(unsigned long *first, unsigned long *last);           // 0x40E490
}
namespace std
{
template <> bool operator< <char, char_traits<char>, allocator<char> >(const string &left, const string &right);   // 0x4B5CA0
}
typedef std::map<std::string, unsigned long> ModelMap_005A1C50;
struct cEffectParseState_005A1C50
{
	char pad_0x000[0xb8];
	ModelMap_005A1C50 models;             // +0x0B8
	char pad_0x0c4[0x2f8 - 0xc4];
	cRZString particleName;      // +0x2F8
	char pad_0x30c[0x33c - 0x30c];
	unsigned long modelId;       // +0x33C
	IdVector_005A1C50 modelIds;           // +0x340
};
extern IdVector_005A1C50 gArguments_005A1C50;      // 0xB22D2C
int FindArguments_005A1C50(IdVector_005A1C50 *arguments, const TokenVector_005A1C50 *tokens, const char *name);   // 0x67A660
class cParticleModelCommand_005A1C50
{
public:
	virtual void vfn_0x00_005A1C50(); virtual void vfn_0x04_005A1C50(); virtual void vfn_0x08_005A1C50();
	virtual void Parse(const TokenVector_005A1C50 &tokens, cEffectParseState_005A1C50 &state);   // +0xC
};
#pragma code_seg(".text$005A1C50")
void cParticleModelCommand_005A1C50::Parse(const TokenVector_005A1C50 &tokens, cEffectParseState_005A1C50 &state)
{
	if (static_cast<const std::string &>(state.particleName) == "")
	{
		cParseError_005A1C50 error("Not in dynamic particle block");
		ThrowException_005A1C50(&error, gParseErrorThrowInfo_005A1C50);
	}
	if (FindArguments_005A1C50(&gArguments_005A1C50, &tokens, 0) > 0)
	{
		IdVector_005A1C50 ids;
		for (unsigned i = 0; i < gArguments_005A1C50.size(); ++i)
		{
			std::string name(tokens[gArguments_005A1C50[i]]);
			for (std::string::iterator c = name.begin(), last = name.end(); c != last; ++c)
				*c = (char)tolower(*c);
			ModelMap_005A1C50::iterator found = state.models.find(name);
			if (found == state.models.end())
			{
				cParseError_005A1C50 error("No such model: '%s'", tokens[gArguments_005A1C50[i]].c_str());
				ThrowException_005A1C50(&error, gParseErrorThrowInfo_005A1C50);
			}
			ids.push_back(state.models[name]);
		}
		if (ids.size() == 1)
		{
			state.modelId = ids[0];
			state.modelIds.clear();
		}
		else
			state.modelIds = ids;
	}
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
