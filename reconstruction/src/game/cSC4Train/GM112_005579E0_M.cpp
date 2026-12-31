#include "RZNodePool.h"
struct G112X_005579E0 : cPoolPages { void Free(void *p); };
#pragma code_seg(".text$005579E0")
void G112X_005579E0::Free(void *p)
{
	if (p)
		FreePoolBlock<0x10000, 0x40000045>(*this, p);
}
#pragma code_seg()
