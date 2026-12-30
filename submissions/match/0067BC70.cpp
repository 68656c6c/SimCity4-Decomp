#include <string>

struct tException_0067BC70   // 0x1c bytes
{
	char data[0x1c];
};

struct tToken_0067BC70
{
	int type;
	std::string text;   // +0x04
};

float ParseNumber_0067BC70(const char *text, char **end);                  // 0x0067BB20
void MakeException_0067BC70(tException_0067BC70 *exception, const char *message);   // 0x0067A250
extern "C" __declspec(noreturn) void __stdcall ThrowException_0067BC70(void *exception, void *type);   // 0x009EF84F
extern char gExceptionType_0067BC70[];   // 0x00B024F4

#pragma code_seg(".text$0067BC70")
unsigned long ParseUnsigned_0067BC70(tToken_0067BC70 *token)
{
	char *end;
	const char *begin = token->text.data();
	unsigned long value = (unsigned long)ParseNumber_0067BC70(begin, &end);
	if (token->text.size() + begin != end)
	{
		tException_0067BC70 exception;
		MakeException_0067BC70(&exception, "Bad unsigned integer");
		ThrowException_0067BC70(&exception, gExceptionType_0067BC70);
	}
	return value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/nSCRes/GM1262_0067BC70_M.cpp
// replaces-volatile: std::string accessors read the pointers again by themselves
