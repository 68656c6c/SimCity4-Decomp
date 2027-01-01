// flags: o1
// Tests whether the processor can run MMX code (the name is a guess).
#include <excpt.h>
#include <mmintrin.h>
#include "sc4_asm.h"

#pragma code_seg(".text$00A66748")
bool IsMMXSupported()
{
	bool supported = true;
	unsigned long features = 0;
	__try
	{
		SC4_CPUID_LEAF1_FEATURES(features);
	}
	__except (EXCEPTION_EXECUTE_HANDLER)
	{
		supported = false;
	}
	if (supported && (features & 0x800000))
	{
		__try
		{
			_mm_empty();
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			supported = false;
		}
		return supported;
	}
	return false;
}
#pragma code_seg()
