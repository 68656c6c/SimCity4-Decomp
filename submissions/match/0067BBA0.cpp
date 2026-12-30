#include <string>

struct tException_0067BBA0   // 0x1c bytes
{
	char data[0x1c];
};

struct tToken_0067BBA0
{
	int type;
	std::string text;   // +0x04
};

float ParseNumber_0067BBA0(const char *text, char **end);                  // 0x0067BB20
void MakeException_0067BBA0(tException_0067BBA0 *exception, const char *message);   // 0x0067A250
extern "C" __declspec(noreturn) void __stdcall ThrowException_0067BBA0(void *exception, void *type);   // 0x009EF84F
extern char gExceptionType_0067BBA0[];   // 0x00B024F4

#pragma code_seg(".text$0067BBA0")
float ParseFloat_0067BBA0(tToken_0067BBA0 *token)
{
	char *end;
	const char *begin = token->text.data();
	float value = ParseNumber_0067BBA0(begin, &end);
	if (token->text.size() + begin != end)
	{
		tException_0067BBA0 exception;
		MakeException_0067BBA0(&exception, "Bad real number");
		ThrowException_0067BBA0(&exception, gExceptionType_0067BBA0);
	}
	return value;
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
// replaces: src/game/nSCRes/PRM_0067BBA0_M.cpp
// replaces-volatile: std::string accessors read the pointers again by themselves
