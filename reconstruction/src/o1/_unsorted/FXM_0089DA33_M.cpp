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
long FixMul16(long a, long b);
struct Glyph_0089DA33;
struct Obj_0089DA33;
struct Font_0089DA33;
struct Sc_0089DA33 { short a, b; long den, rnd, fx; short mode; };
struct T2K_0089DA33;
extern "C" {
}
#pragma code_seg(".text$0089DA33")
static void T2K_ScaleArr(short *src, long *dst, Sc_0089DA33 *s, int n)
{
	short a = s->a; long rnd = s->rnd; int i; int j;
	switch (s->mode) {
	case 0: {
		short sh = s->b;
		for (j = 0; j < n; j++)
			dst[j] = (src[j] * a + rnd) >> sh;
		break; }
	case 1: {
		long den = s->den;
		for (i = 0; i < n; i++) {
			long q;
			long v = src[i] * a;
			if (v >= 0) q = (v + rnd) / den; else q = -((rnd - v) / den);
			dst[i] = q;
		}
		break; }
	case 2: {
		long fx = s->fx;
		for (i = 0; i < n; i++)
			dst[i] = FixMul16(fx, src[i]);
		break; }
	}
}
#pragma code_seg()
