#include "RZNodePool.h"
struct G113X_008020F0 : cPoolPages { void Free(void *p); };
#pragma code_seg(".text$008020F0")
void G113X_008020F0::Free(void *p)
{
	if (p)
		FreePoolBlock<0x4000, 0x4000004a>(*this, p);
}
#pragma code_seg()
