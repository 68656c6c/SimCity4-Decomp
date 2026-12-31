#include "RZNodePool.h"
struct G113X_00653520 : cPoolPages { void Free(void *p); };
#pragma code_seg(".text$00653520")
void G113X_00653520::Free(void *p)
{
	if (p)
		FreePoolBlock<0x10000, 0x40000043>(*this, p);
}
#pragma code_seg()
