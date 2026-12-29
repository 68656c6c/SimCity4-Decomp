 typedef unsigned short wchar_t;
#define true 1
#define false 0
struct Sub6_0064F9A0 { int a[3]; void M_007ced60(const Sub6_0064F9A0 *s); };
struct T3 { int a, b, c; };
struct E30_0064F9A0 { int a, b, c, d, e; char f, g; Sub6_0064F9A0 s; T3 t; };
#pragma code_seg(".text$0064F9A0")
E30_0064F9A0 * FUN_0064f9a0_0064F9A0(E30_0064F9A0 *p, unsigned n, const E30_0064F9A0 *src)
{
    E30_0064F9A0 *cur = p;
    for (; n > 0; --n, ++cur) {
        if (cur != 0) {
            cur->a = src->a;
            cur->b = src->b;
            cur->c = src->c;
            cur->d = src->d;
            cur->e = src->e;
            cur->f = src->f;
            cur->g = src->g;
            cur->s.M_007ced60(&src->s);
            cur->t = src->t;
        }
    }
    return cur;
}
#pragma code_seg()
