//@@block 005A24C0
#include <map>
#include <vector>

#include <ctype.h>
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
// codegen-only: the default and the copy constructor of std::string stay out of line (0x00408050, 0x00408A20) in this
// whole unit (0x0059DB00-0x005A24C0), as in the matched siblings 0x0059E600 and 0x005A0D40.
namespace std
{
template <> basic_string<char, char_traits<char>, allocator<char> >::basic_string();   // 0x408050
template <> inline __declspec(noinline)
basic_string<char, char_traits<char>, allocator<char> >::basic_string(const basic_string<char, char_traits<char>, allocator<char> > &source)
	: _String_base<char, allocator<char> >(source.get_allocator())
{
	_M_range_initialize(source._M_start, source._M_finish);
}
}
#include "cRZString.h"
#include "gzcom.h"

typedef std::vector<cRZString> TokenVector_005A24C0;
typedef std::vector<unsigned long> IdVector_005A24C0;
struct cScriptBinding_005A24C0
{
	int priority;
	std::string name;
	bool used;
};
typedef std::map<std::string, cScriptBinding_005A24C0> BindingMap_005A24C0;
struct cEffectParseState_005A24C0
{
	char pad_0x000[0x4b0];
	BindingMap_005A24C0 bindings;         // +0x4B0, as in 0x005A0D40
};
extern IdVector_005A24C0 gArguments_005A24C0;      // 0xB22D2C
int FindArguments_005A24C0(IdVector_005A24C0 *arguments, TokenVector_005A24C0 *tokens, int count);   // 0x67A660
int ParseInt_005A24C0(const cRZString &token);   // 0x67BC00
class cBindingCommand_005A24C0
{
public:
	virtual void vfn_0x00_005A24C0(); virtual void vfn_0x04_005A24C0(); virtual void vfn_0x08_005A24C0();
	virtual void Parse(TokenVector_005A24C0 &tokens, cEffectParseState_005A24C0 &state);   // +0xC
};
#pragma code_seg(".text$005A24C0")
void cBindingCommand_005A24C0::Parse(TokenVector_005A24C0 &tokens, cEffectParseState_005A24C0 &state)
{
	FindArguments_005A24C0(&gArguments_005A24C0, &tokens, 2);
	cScriptBinding_005A24C0 binding;
	std::string &argument = tokens[gArguments_005A24C0[0]];
	std::string name(argument.begin(), argument.end());
	binding.priority = ParseInt_005A24C0(tokens[gArguments_005A24C0[1]]);
	binding.used = false;
	if (gArguments_005A24C0.size() > 2)
		binding.name = tokens[gArguments_005A24C0[2]];
	state.bindings.insert(BindingMap_005A24C0::value_type(name, binding));
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
