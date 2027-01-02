// 00417A00: string assign from C string = Set(s, strlen(s)) (plain strlen intrinsic)
#include <string.h>
struct G1725Str_417A00_00417A00 { void Set(const char *s, int n); /* 0x4178F0 */ void FromScriptText(const char *s); };
#pragma code_seg(".text$00417A00")
void G1725Str_417A00_00417A00::FromScriptText(const char *s) { Set(s, strlen(s)); }
#pragma code_seg()
