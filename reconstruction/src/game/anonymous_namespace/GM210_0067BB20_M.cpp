#include "cParseError.h"
double __cdecl FUN_0067ba40(char** s);
#pragma code_seg(".text$0067BB20")
double __cdecl ParseExpression_0067BB20(char* s, char** end) {
	if (!*s) {
		throw nSCRes::cParseError("empty expression");
	}
	double d = FUN_0067ba40(&s);
	if (*s) {
		throw nSCRes::cParseError("Garbage at end of expression");
	}
	if (end) *end = s;
	return d;
}
#pragma code_seg()
