#include <string>
#include "cParseError.h"

struct tToken_0067BBA0
{
	int type;
	std::string text;   // +0x04
};

float ParseNumber_0067BBA0(const char *text, char **end);                  // 0x0067BB20

#pragma code_seg(".text$0067BBA0")
float ParseFloat_0067BBA0(tToken_0067BBA0 *token)
{
	char *end;
	const char *begin = token->text.data();
	float value = ParseNumber_0067BBA0(begin, &end);
	if (token->text.size() + begin != end)
	{
		throw nSCRes::cParseError("Bad real number");
	}
	return value;
}
#pragma code_seg()
