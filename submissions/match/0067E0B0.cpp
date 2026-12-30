#include <string>

extern "C" void *__cdecl memchr(const void *data, int value, unsigned int count);
#pragma function(memchr)

class cIGZString_0067E0B0
{
	void *vtable;
};

class cRZString_0067E0B0 : public cIGZString_0067E0B0, public std::string
{
public:
	void Trim();   // 0x0090E8A6

private:
	int refCount;
};

class cLineReader_0067E0B0
{
public:
	bool ReadLine(const char **first, const char **last);   // 0x0067C240
	bool ReadKeyAndValue(cRZString_0067E0B0 &key, cRZString_0067E0B0 &value);
};

inline const char *Find_0067E0B0(const char *first, const char *last, char value)
{
	return (const char *)memchr(first, value, last - first);
}

#pragma code_seg(".text$0067E0B0")
// Splits the next line at the first '='.
bool cLineReader_0067E0B0::ReadKeyAndValue(cRZString_0067E0B0 &key, cRZString_0067E0B0 &value)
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
// replaces: src/game/anonymous_namespace/PRM_0067E0B0_M.cpp
// replaces-volatile: real std::string and an inline find
