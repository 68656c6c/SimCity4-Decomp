// flags: o1
// Origin: Type Solutions T2K font scaler, t2k.c (names inferred from the public T2K source).
// Helpers of T2K_RenderGlyph and T2K_NewTransformation: file-static, with a register argument in the original.
#define M(T, p, off) (*(T *)((char *)(p) + (off)))
long FixMul16(long a, long b);
struct T2K_0089D9D9;
struct Font_0089D9D9;
struct Sc_0089D9D9 { short a, b; long den, rnd, fx; short mode; };   // scale factor in one of three forms
extern "C" void Hint_8a707c(void *h, long xp, long yp);
#pragma code_seg(".text$0089D9D9")
static __declspec(noinline) void T2K_CheckPpem_0089D9D9(T2K_0089D9D9 *t)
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
#pragma code_seg(".text$0089DA33")
static __declspec(noinline) void T2K_ScaleArr_0089D9D9(short *src, long *dst, Sc_0089D9D9 *s, int n)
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
#pragma code_seg(".text$0089DAEC")
static __declspec(noinline) void T2K_SetMatrix_0089D9D9(T2K_0089D9D9 *t, int flag, long *m, long xp, long yp)
{
	M(long, t, 8) = m[0];
	M(long, t, 0xc) = m[1];
	M(long, t, 0x10) = m[2];
	M(long, t, 0x14) = m[3];
	M(long, t, 0x1c) = (M(long, t, 8) == 0x10000 && M(long, t, 0xc) == 0 && M(long, t, 0x10) == 0 && M(long, t, 0x14) == 0x10000);
	M(long, t, 0x124) = xp;
	M(long, t, 0x128) = yp;
	if (flag)
		T2K_CheckPpem_0089D9D9(t);
}
#pragma code_seg()

// Anchor: keeps the register-convention statics referenced (their real caller T2K_RenderGlyph, 0x0089E2DA,
// is a near miss).
template<int N> struct cT2KRenderAnchor_0089D9D9
{
	static __declspec(noinline) void Run(T2K_0089D9D9 *t, short *src, long *dst, Sc_0089D9D9 *s, int n, long *m)
	{
		T2K_SetMatrix_0089D9D9(t, 0, m, n, n);
		T2K_SetMatrix_0089D9D9(t, 1, m + 4, n, 0);
		T2K_ScaleArr_0089D9D9(src, dst, s, n);
		T2K_ScaleArr_0089D9D9(src + n, dst + n, s + 1, n);
	}
};
template struct cT2KRenderAnchor_0089D9D9<0>;
