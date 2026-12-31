#include "RZNodePool.h"
struct G113X_00648970 : cPoolPages { void Free(void *p); };
#pragma code_seg(".text$00648970")
void G113X_00648970::Free(void *p)
{
	if (p)
		FreePoolBlock<0x10000, 0x4000004c>(*this, p);
}
#pragma code_seg()
