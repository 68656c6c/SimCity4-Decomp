#include "RZNodePool.h"
struct G88X_005EEE90 : cPoolPages { void Free(void *p); };
#pragma code_seg(".text$005EEE90")
void G88X_005EEE90::Free(void *p)
{
	if (p)
		FreePoolBlock<0x4000, 0x40000052>(*this, p);
}
#pragma code_seg()
