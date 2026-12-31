typedef long long longlong;
typedef int code(...);
 typedef unsigned short wchar_t;


#pragma code_seg(".text$005B0AF0")
struct T_5B0AF0 {
	char *b, *e, *c; int d;
	void Assign(const char *x, const char *y, const char *t);   // 0x00408a70
	T_5B0AF0 &operator=(const T_5B0AF0 &o) { if (&o != this) { char t; Assign(o.b, o.e, &t); } d = o.d; return *this; }
};
T_5B0AF0 *FUN_005b0af0(T_5B0AF0 *first, T_5B0AF0 *last, T_5B0AF0 *res)
{
	int n = last - first;
	for (; n > 0; --n) {
		*--res = *--last;
	}
	return res;
}
#pragma code_seg()





