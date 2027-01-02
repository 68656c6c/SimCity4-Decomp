// Sound library, SSE version: dst[i] += level * src[i] for count samples, from the end to the start.
// Written by hand in assembly in the original; the body is in sc4_asm.h.
#include "sc4_asm.h"

#pragma code_seg(".text$0086FB50")
SC4_DEFINE_MIX_SAMPLES_SSE(FUN_0086FB50)
#pragma code_seg()
