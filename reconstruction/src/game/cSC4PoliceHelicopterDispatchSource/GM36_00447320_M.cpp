#include "cSC4FirePlaneDispatchSource.h"

struct G36E12 { void D(int a); };
struct G36C { int a, b, c, d; G36C(const G36C &o); void Copy(const G36C &o); };
#pragma code_seg(".text$00447320")
void __cdecl G36_00447320(G36E12 *first, G36E12 *last, int a)
{
    for (; first != last; first = (G36E12 *)((char *)first + 12))
        first->D(a);
}
#pragma code_seg(".text$006DFAF0")
uint32_t cSC4FirePlaneDispatchSource::Release()
{
	if (refCount > 1)
		return --refCount;
	Shutdown();
	delete this;
	return 0;
}
#pragma code_seg()
