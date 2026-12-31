#include <string>
#include "cParseError.h"

struct tToken_0067BC70
{
	int type;
	std::string text;   // +0x04
};

float ParseNumber_0067BC70(const char *text, char **end);                  // 0x0067BB20

#pragma code_seg(".text$0067BC70")
unsigned long ParseUint_0067BC70(tToken_0067BC70 *token)
{
	char *end;
	const char *begin = token->text.data();
	unsigned long value = (unsigned long)ParseNumber_0067BC70(begin, &end);
	if (token->text.size() + begin != end)
	{
		throw nSCRes::cParseError("Bad unsigned integer");
	}
	return value;
}
#pragma code_seg()
