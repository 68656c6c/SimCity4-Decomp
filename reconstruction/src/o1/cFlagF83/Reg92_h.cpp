// flags: o1
// Stream-related small members (0x92B33A-0x92B55A): names inferred.
#include "gzcom.h"

struct cFlagF83 { bool Ret1(unsigned a, unsigned b); };   // 0x0092B33A
#pragma code_seg(".text$0092B33A")
bool cFlagF83::Ret1(unsigned a, unsigned b) { return true; }

struct sBufF83 { unsigned char *cur; int n; };
struct cSBF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0;
	virtual int Underflow() = 0;   // 7
	virtual int Uflow() = 0;       // 8
	sBufF83 *buf;
	int Bump();   // 0x0092B468
	int Peek();   // 0x0092B484
};
#pragma code_seg(".text$0092B484")
int cSBF83::Peek()
{
	if (buf->n > 0)
		return *buf->cur;
	return Underflow();
}
#pragma code_seg()
