#include <string.h>
#include <string>
#include "cRZString.h"

unsigned long RZHexToULong_0081EBD0(const char *text);   // 0x0090FCEF

class cRZNetCommandGenerator_0081EBD0
{
public:
	static void __stdcall DecodeHTTPCommandLine(const cRZString *line, cRZString *command);
};

#pragma code_seg(".text$0081EBD0")
void __stdcall cRZNetCommandGenerator_0081EBD0::DecodeHTTPCommandLine(const cRZString *line, cRZString *command)
{
	// The command starts behind the first '=', or is the whole line.
	uint32_t index = line->find('=', 0);
	if (index == cRZString::npos)
		index = 0;
	else
		++index;

	uint32_t length = line->size();
	for (; index < length; ++index)
	{
		char c = (*line)[index];
		if (c == '+')
			*command += ' ';
		else if (c == '%')
		{
			++index;
			if (index + 1 < length)
			{
				char digits[3];
				digits[0] = (*line)[index];
				digits[1] = (*line)[index + 1];
				digits[2] = 0;
				*command += static_cast<char>(RZHexToULong_0081EBD0(digits));
				++index;
			}
		}
		else
			*command += c;
	}
	command->Trim();
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
