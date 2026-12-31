#include <string>
#include "gzcom.h"
#include "cRZString.h"

#pragma code_seg(".text$00670E10")
// Takes the next comma_00670E10-separated token of text; a token in double quotes is returned without them.
cRZString GetUnquotedString_00670E10(cRZString *text)
{
	cRZString result;
	cRZString comma_00670E10(",");
	text->LTrim();
	if (text->Strlen() == 0)
		return result;
	if (*text->ToChar() == '"')
	{
		cRZString quote("\"");
		result = text->SplitToken(quote.ToChar());
		result = text->SplitToken(quote.ToChar());
		quote = text->SplitToken(comma_00670E10.ToChar());
	}
	else
	{
		result = text->SplitToken(comma_00670E10.ToChar());
		if (result.Strlen() == 0)
			result = *text;
	}
	return result;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
