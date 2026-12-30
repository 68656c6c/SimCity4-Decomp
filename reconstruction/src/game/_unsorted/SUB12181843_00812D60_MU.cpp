// The root interface has no vtable stores in this object (see gzcom.h).
#define GZ_UNKNOWN_NOVTABLE
#include <string.h>
#include <string>
#include "gzcom.h"

#include <list>
#include "cRZString.h"

struct Token
{
	cRZString name;
	int value;
};
typedef std::list<Token> TokenList;

class cTokenParser
{
public:
	bool TokenizeText(const cRZString &text, TokenList &tokens);

private:
	bool ParseToken(const char *line, Token &token, int mode);   // 0x00812DE0

	char pad_0x0[0xc];
	int mode;
};

#pragma code_seg(".text$00812D60")
// Copies the line at position (with its newline) to line, zero-terminated, and moves position past it.
bool GetNextLine(cRZString &line, const cRZString &text, uint32_t &position)
{
	if (position >= text.size())
		return false;
	uint32_t end = position;
	while (end < text.size())
	{
		if (text[end] == '\n')
			break;
		++end;
	}
	if (end < text.size())
		++end;
	const char *start = text.begin() + position;
	line.assign(start, start + (end - position));
	line.push_back('\0');
	position = end;
	return true;
}
#pragma code_seg()

#pragma code_seg(".text$00816230")
bool cTokenParser::TokenizeText(const cRZString &text, TokenList &tokens)
{
	cRZString line;
	uint32_t position = 0;
	Token token;
	tokens.erase(tokens.begin(), tokens.end());
	while (GetNextLine(line, text, position))
	{
		if (ParseToken(line.c_str(), token, mode))
			tokens.push_back(token);
	}
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
// merge-into: src/game/_unsorted/SUB12181843_00812D60_MU.cpp
// merge-vas: 00816230
