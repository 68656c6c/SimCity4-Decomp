// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "cRZString.h"
namespace _STL
{
// codegen-only: the game's string range constructor (0x00408420) and the copies expanded in this function go char by
// char, not with memmove as this STLport configuration does.
template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } };
}
#include "gzcom.h"
#include <vector>

class HTTPMessage_0081ACF0
{
public:
	int ParseHeader(const std::string &text);

private:
	typedef std::pair<std::string, std::string> Header;

	char pad_0x00[0x58];
	std::vector<Header> mHeaders;   // +0x58
};

// Splits the header lines ("name: value") of a message. A line that starts with a blank continues the value of the
// line before it.
#pragma code_seg(".text$0081ACF0")
int HTTPMessage_0081ACF0::ParseHeader(const std::string &text)
{
	cRZString name;
	cRZString value;
	uint32_t i = 0;
	uint32_t length = text.size();
	bool lineStart = true;
	bool inName = true;

	for (; i < length; ++i)
	{
		if (lineStart)
		{
			lineStart = false;
			if (text[i] == ' ' || text[i] == '\t')
			{
				for (++i; i < length; ++i)
				{
					if (text[i] != ' ' && text[i] != '\t')
					{
						--i;
						break;
					}
				}
				inName = false;
				continue;
			}
		}
		if (text[i] == ':' && value.size() == 0)
		{
			for (++i; i < length; ++i)
			{
				if (text[i] != ' ' && text[i] != '\t')
				{
					--i;
					break;
				}
			}
			inName = false;
		}
		else if (text[i] != '\r' && text[i] != '\n')
		{
			if (inName)
				name += text[i];
			else
				value += text[i];
		}
		else
		{
			for (++i; i < length; ++i)
			{
				if (text[i] != '\r' && text[i] != '\n')
				{
					--i;
					break;
				}
			}
			lineStart = true;
			if (i + 1 >= length || text[i + 1] != ' ')
			{
				if (name.size() != 0)
				{
					Header header(name, value);
					mHeaders.push_back(header);
				}
				name.erase();
				value.erase();
				inName = true;
			}
		}
	}
	if (name.size() != 0 && value.size() != 0)
		mHeaders.push_back(Header(name, value));
	return mHeaders.size();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
