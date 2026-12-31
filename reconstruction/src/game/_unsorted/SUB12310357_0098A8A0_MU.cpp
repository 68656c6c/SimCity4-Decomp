// HLS to RGB, byte variant (inferred name): hue in 256 steps, lightness and saturation 0 to 255.
// No aliasing: the original stores r before g for a grey colour, although it loads g first, and stores b behind both pops.
// The float variant 0098AA90 has these stores in the other order, and agrees with the option too: it inlines fabs(float),
// and an inline function defined before the option (here in <math.h>) switches it off in its caller.
typedef unsigned char uint8_t;

int __cdecl Hue2RGB98A9A0(float n1, float n2, float hue);   // 0x0098A9A0

#pragma optimize("a", on)
#pragma code_seg(".text$0098A8A0")
void __cdecl HlsToRgb98A8A0(uint8_t h, uint8_t l, uint8_t s, uint8_t *r, uint8_t *g, uint8_t *b)
{
	if (s == 0)
	{
		*r = *g = *b = l;
		return;
	}
	double lightness = l * (1.0 / 255.0);
	double saturation = s * (1.0 / 255.0);
	double m2;
	if (lightness < 0.5)
		m2 = lightness * (saturation + 1.0);
	else
		m2 = lightness + saturation - lightness * saturation;
	double m1 = 2 * lightness - m2;
	double hue = h * (360.0 / 256.0);
	*r = (uint8_t)Hue2RGB98A9A0(m1, m2, hue + 120.0);
	*g = (uint8_t)Hue2RGB98A9A0(m1, m2, hue);
	*b = (uint8_t)Hue2RGB98A9A0(m1, m2, hue - 120.0);
}
#pragma code_seg()
// submitted: 68656c6c; model claude-opus-5-6
