#include <string>
#include <vector>
#include <ctype.h>
#include "gzcom.h"
#include "cRZString.h"

class cIGZExceptionBase
{
public:
	cIGZExceptionBase(const cIGZExceptionBase &other);   // 0x00596740
	virtual void vfn_0x00();
};
namespace nSCRes
{
class cParseError : public cIGZExceptionBase   // vtable 0x00AA0328
{
public:
	cParseError(const char *format, ...);     // 0x0067A250
	cParseError(const cParseError &other);    // 0x0059BD70
	~cParseError();                           // 0x005998C0
	int code;            // 0x04
	cRZString message;   // 0x08
};
}
using nSCRes::cParseError;

extern const char *DAT_00b0d058;   // characters that start a parameter reference
extern cRZString DAT_00b46970;     // characters between which an argument is put in parentheses

struct Macro
{
	char pad_0x00[0x14];   // TODO(layout): members not used here
	std::vector<cRZString> parameters;   // 0x14: the names of the parameters
	void Expand(cRZString &text, const std::vector<cRZString> &arguments);
};

#pragma code_seg(".text$00678000")
// Replaces every parameter reference ("$name" or "${name}") in the text with the argument of the same index.
void Macro::Expand(cRZString &text, const std::vector<cRZString> &arguments)
{
	cRZString result;
	uint32_t pos = 0;
	while (pos < text.size())
	{
		uint32_t start = text.find_first_of(DAT_00b0d058, pos);
		result.append(text, pos, start - pos);
		if (start == std::string::npos)
			break;
		uint32_t end = start + 1;
		if (end < text.size() && text[end] == '{')
		{
			++start;
			++end;
		}
		while (end < text.size())
		{
			char c = text[end];
			if (!isalpha(c) && !isdigit(c) && c != '_' && c != ':')
				break;
			++end;
		}
		cRZString name(text, start + 1, end - start - 1);
		// the original leaves the search loop past the test of the index: the result is a flag
		uint32_t index;
		bool found = false;
		for (index = 0; index < parameters.size(); ++index)
		{
			if (name == parameters[index])
			{
				found = true;
				break;
			}
		}
		if (!found)
			throw cParseError("Unknown parameter: '%s'", name.c_str());

		// an argument next to other text is put in parentheses when it stands between separators
		const bool wrap = (start != 0 || end != text.size())
			&& (start == 0 || DAT_00b46970.find(text[start - 1]) != std::string::npos)
			&& (end == text.size() || DAT_00b46970.find(text[end]) != std::string::npos);
		if (wrap)
			result += "(";
		result += arguments[index];
		if (wrap)
			result += ")";

		// the original stores the position here, before the test for the closing brace
		pos = end;
		if (pos < text.size() && text[pos] == '}')
			++pos;
	}
	text = result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
