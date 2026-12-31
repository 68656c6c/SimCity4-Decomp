// HLS to RGB, byte variant (inferred name): hue in 256 steps of 1.40625 degrees.
// No aliasing: the original keeps two byte stores one instruction behind the stack accesses next to them.
// Of the 13 matched colour functions at 0098A070 to 0098AA90 twelve match with the option too; 0098AA90 needs it off, as does 0098ABD0 behind them.
#pragma optimize("a", on)
typedef unsigned char u8;
#define INV255 0.00392156862745098
int __cdecl Hue2RGB98A9A0(float n1, float n2, float hue);
#pragma code_seg(".text$0098A8A0")
void __cdecl HlsToRgb98A8A0(u8 h, u8 l, u8 s, u8 *r, u8 *g, u8 *b)
{
	if (s == 0)
	{
		*r = *g = *b = l;
		return;
	}
	double L = l * INV255;
	double S = s * INV255;
	double m2;
	if (L < 0.5)
		m2 = L * (S + 1.0);
	else
		m2 = L + S - L * S;
	double m1 = 2 * L - m2;
	double H = h * 1.40625;
	*r = Hue2RGB98A9A0(m1, m2, H + 120.0);
	*g = Hue2RGB98A9A0(m1, m2, H);
	float hh = H - 120.0;
	*b = Hue2RGB98A9A0(m1, m2, hh);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
