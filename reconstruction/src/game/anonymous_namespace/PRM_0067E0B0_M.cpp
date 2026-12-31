#include <string>
#include "cRZString.h"

extern "C" void *__cdecl memchr(const void *data, int value, unsigned int count);

class cLineReader_0067E0B0
{
public:
	bool ReadLine(const char **first, const char **last);   // 0x0067C240
	bool ReadKeyAndValue(cRZString &key, cRZString &value);
};

inline const char *Find_0067E0B0(const char *first, const char *last, char value)
{
	return (const char *)memchr(first, value, last - first);
}

#pragma code_seg(".text$0067E0B0")
// Splits the next line at the first '='.
bool cLineReader_0067E0B0::ReadKeyAndValue(cRZString &key, cRZString &value)
{
	const char *first, *last;
	{
		const char *lineFirst, *lineLast;
		if (!ReadLine(&lineFirst, &lineLast))
			return false;
		last = lineLast;
		first = lineFirst;
	}
	const char *separator = Find_0067E0B0(first, last, '=');
	if (!separator)
		return false;
	key.assign(first, separator);
	key.Trim();
	value.assign(separator + 1, last - separator - 1);
	value.Trim();
	return true;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
