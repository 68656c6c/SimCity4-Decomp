// flags: o1
// NEAR MISS (f177): T2K_E2DA (T2K_RenderGlyphInternal) 0x89E2DA, 3314 vs 3319 bytes. First 160 instructions identical;
// remaining diff starts at the composite-component a1/b decode (original keeps a1/b in edx/eax until the join, ours spills at load).
// Statics (CheckPpem 89D9D9, ScaleArr 89DA33, SetMatrix 89DAEC) MATCH; T2K_Release (89E1F5) copied from T2K_api_ok.cpp.
// Must be merged into T2K_api_ok.cpp (T2K_Release is a register-argument static there).
#include <setjmp.h>
#include <string.h>
#pragma intrinsic(memset)
#include "tsiMemObject.h"
typedef unsigned long uint32;
#define M(T, p, off) (*(T *)((char *)(p) + (off)))
struct Glyph_0089D9D9;
struct Obj_0089D9D9;
struct Font_0089D9D9;
struct T2K_0089D9D9;
extern "C" {
void Hint_8a707c(void *h, long xp, long yp);
}
#pragma code_seg(".text$0089D9D9")
static void T2K_CheckPpem(T2K_0089D9D9 *t)
{
	if (M(long, t, 0x168) != M(long, t, 0x124) || M(long, t, 0x16c) != M(long, t, 0x128)) {
		Font_0089D9D9 *f = M(Font_0089D9D9 *, t, 0x180);
		if (M(void *, f, 0x30)) {
			M(unsigned char, t, 0x170) = 0;
			Hint_8a707c(M(void *, f, 0x30), M(long, t, 0x124), M(long, t, 0x128));
		}
		M(long, t, 0x168) = M(long, t, 0x124);
		M(long, t, 0x16c) = M(long, t, 0x128);
	}
}
#pragma code_seg()
