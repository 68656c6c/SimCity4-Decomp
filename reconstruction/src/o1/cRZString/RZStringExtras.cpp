// flags: o1
// cRZString extras (BeginsWith ... SplitTokenSeparated, MakeLower/Upper).
// Names of LTrim/RTrim/Mid/Left/Strcat/SplitTokenDelimited are inferred (Scion).
#include <string.h>
#include <string>
#include <vector>
#include <algorithm>
#include "cRZString.h"

#pragma code_seg(".text$0090E443")
bool cRZString::BeginsWith(const char *needle, uint32_t len)
{
	if (len <= size())
	{
		for (uint32_t i = 0; i < len; i++)
		{
			if ((*this)[i] != needle[i])
				return false;
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$0090E478")
bool cRZString::EndsWith(const char *needle, uint32_t len)
{
	uint32_t sz = size();
	if (len <= sz)
	{
		for (uint32_t i = 1; i <= len; i++)
		{
			if (data()[sz - i] != needle[len - i])
				return false;
		}
		return true;
	}
	return false;
}

#pragma code_seg(".text$0090E5DC")
bool cRZString::SplitTokenDelimited(char delimiter)
{
	uint32_t pos = find(delimiter);
	if (pos == npos)
	{
		erase();
		return false;
	}
	erase(0, pos + 1);
	return true;
}

#pragma code_seg(".text$0090E869")
void cRZString::LTrim()
{
	erase(0, find_first_not_of(" \t", 0));
}

#pragma code_seg(".text$0090E887")
void cRZString::RTrim()
{
	erase(find_last_not_of(" \t", npos) + 1, npos);
}

#pragma code_seg(".text$0090E8A6")
void cRZString::Trim()
{
	LTrim();
	RTrim();
}

#pragma code_seg(".text$0090EA42")
cRZString &cRZString::Strcat(const char *str)
{
	append(str);
	return *this;
}

#pragma code_seg(".text$0090EA57")
cRZString cRZString::Mid(uint32_t position, uint32_t count) const
{
	if (position >= size())
		return cRZString();
	uint32_t remaining = size() - position;
	return cRZString(*this, position, (std::min)(remaining, count));
}

#pragma code_seg(".text$0090F45F")
cRZString cRZString::Left(uint32_t count) const
{
	if (count > size())
		return *this;
	return Mid(0, count);
}

#pragma code_seg(".text$0090F4B3")
cRZString cRZString::Right(uint32_t count) const
{
	if (count > size())
		return *this;
	return Mid(size() - count, count);
}

#pragma code_seg(".text$0090F335")
bool cRZString::SplitTokenDelimited(char delimiter, cRZString &token)
{
	uint32_t pos = find(delimiter);
	if (pos == npos)
	{
		token.erase();
		swap(token);
		return false;
	}
	token.assign(*this, 0, pos);
	erase(0, pos + 1);
	return true;
}

#pragma code_seg(".text$0090F39D")
bool cRZString::SplitTokenSeparated(char delimiter, cRZString &token)
{
	while (true)
	{
		uint32_t pos = find(delimiter);
		if (pos == npos)
		{
			if (empty())
				return false;
			token.erase(0, npos);
			token.swap(*this);
			return true;
		}
		uint32_t next = find_first_not_of(delimiter, pos);
		if (pos > 0)
		{
			token.assign(*this, 0, pos);
			erase(0, next);
			return true;
		}
		erase(0, next);
	}
}

#pragma code_seg()
