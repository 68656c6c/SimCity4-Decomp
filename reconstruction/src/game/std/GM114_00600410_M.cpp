#include <map>

struct G114R_00600410 {
	char unknown_0x00[0x20];
	std::map<unsigned long, void *> sub;
	void AddUnknownTokenReplacementMethod(unsigned long a, void *b, char c);
};

#pragma code_seg(".text$00600410")
void G114R_00600410::AddUnknownTokenReplacementMethod(unsigned long a, void *b, char c)
{
	std::pair<const unsigned long, void *> value(a, b);
	if (c)
		sub.insert(value);
	else
		sub.erase(value.first);
}
#pragma code_seg()
