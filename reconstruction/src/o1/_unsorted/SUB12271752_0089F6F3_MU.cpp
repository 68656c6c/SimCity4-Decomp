// flags: o1
// Origin: Type Solutions T2K font scaler, t1.c (Type 1 font parser; names inferred from the public T2K source).
// Number parsing and glyph lookup helpers: file-static, with a register argument in the original.
typedef unsigned char uchar;
typedef unsigned short ushort;
long FixDiv16(long a, long b);   // 0x008A1D6C

struct T1Class_0089F6F3
{
	char pad_0x00[0x30];
	short numCharStrings;   // +0x30
	char pad_0x32[0x38 - 0x32];
	ushort *charCodes;      // +0x38
};

// skips to the next digit or '-', then reads a decimal integer
#pragma code_seg(".text$0089F6B3")
static __declspec(noinline) short ParseInt_0089F6F3(const uchar *s)
{
	ushort v = 0;
	uchar c;
	for (;;) {
		c = *s;
		if (c >= 0x30 && c <= 0x39) break;
		if (c == 0x2D) break;
		s++;
	}
	if (c == 0x2D)
		s++;
	while (*s >= 0x30 && *s <= 0x39) {
		v = v * 10 + *s - 0x30;
		s++;
	}
	return c == 0x2D ? -(short)v : (short)v;
}

// reads a decimal fraction ("-0.001", "1.5e-3") as 16.16; expAdj shifts the decimal point of the fraction
#pragma code_seg(".text$0089F6F3")
static __declspec(noinline) long ParseFixed_0089F6F3(const uchar *s, int expAdj)
{
	uchar sign;
	unsigned long whole = 0;
	for (;;) {
		sign = *s;
		if ((sign >= 0x30 && sign <= 0x39) || sign == 0x2D || sign == 0x2E)
			break;
		s++;
	}
	if (sign == 0x2D)
		s++;
	uchar c;
	while ((c = *s) >= 0x30 && c <= 0x39) {
		whole = whole * 10 + c - 0x30;
		s++;
	}
	long result = whole << 16;
	if (*s == 0x2E) {
		s++;
		long frac = 0;
		long scale = 1;
		uchar d;
		while ((d = *s) >= 0x30 && d <= 0x39) {
			if (scale < 100000000) {
				scale *= 10;
				frac = frac * 10 + d - 0x30;
			}
			s++;
		}
		int e;
		uchar x = *s;
		if (x == 0x45 || x == 0x65)
			e = ParseInt_0089F6F3(s + 1);
		else
			e = 0;
		e += expAdj;
		while (e > 0) {
			frac *= 10;
			e--;
		}
		if (e < 0) {
			e = -e;
			do {
				scale *= 10;
			} while (--e);
		}
		result += FixDiv16(frac, scale);
	}
	return sign == 0x2D ? -result : result;
}

// index of a character code in the font's encoding (numCharStrings if there is none)
#pragma code_seg(".text$0089FCAB")
static __declspec(noinline) short T1FindCode_0089F6F3(T1Class_0089F6F3 *t, ushort code)
{
	int n = t->numCharStrings;
	ushort *codes = t->charCodes;
	int i;
	for (i = 0; i < n; i++)
		if (codes[i] == code)
			break;
	return (short)i;
}
#pragma code_seg()

// Anchor: keeps the register-convention statics referenced (their real callers T1ReadMatrix, T1GetIntArray
// and ExecuteT1 are near misses).
template<int N> struct cT1ParseAnchor_0089F6F3
{
	static __declspec(noinline) long Run(T1Class_0089F6F3 *t, const uchar *text, ushort code)
	{
		long sum = ParseInt_0089F6F3(text);
		sum += ParseFixed_0089F6F3(text, 0);
		sum += ParseFixed_0089F6F3(text, 3);
		sum += T1FindCode_0089F6F3(t, code);
		return sum + T1FindCode_0089F6F3(t, (ushort)sum);
	}
};
template struct cT1ParseAnchor_0089F6F3<0>;
