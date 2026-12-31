// flags: o1
// Tokenize a text and hand the first token to a virtual (0x92AA4A).
#include <string.h>
#include "gzcom.h"

struct StrF83 { StrF83(); ~StrF83(); char d[0x14]; };   // 0x00578390, 0x00414250
bool __cdecl Tokenize910BD3(const char *s, unsigned len, int sep, StrF83 *out, unsigned *count);   // 0x00910BD3

struct cTokF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0; virtual void vfn_0x28() = 0; virtual void vfn_0x2c() = 0;
	virtual void *Take(StrF83 *s) = 0;   // 12
	void *GetCommandIDFromCommandString(const char *str, unsigned len);   // 0x0092AA4A
};
#pragma code_seg(".text$0092AA4A")
void *cTokF83::GetCommandIDFromCommandString(const char *str, unsigned len)
{
	if (str)
	{
		if (len == (unsigned)-1)
			len = strlen(str);
		StrF83 arr[1];
		unsigned count = 1;
		if (Tokenize910BD3(str, len, 0x20, arr, &count) && count)
			return Take(&arr[0]);
	}
	return 0;
}
#pragma code_seg()
