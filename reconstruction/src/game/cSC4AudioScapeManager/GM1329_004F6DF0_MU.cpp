//@@block 004F6DF0

extern float G1329g_00b21ae8_004F6DF0;
struct G1329P_004F6DF0_004F6DF0 { float u_004F6DF0, v; G1329P_004F6DF0_004F6DF0(float a, float b) : u_004F6DF0(a), v(b) {} };
struct G1329E_004F6DF0_004F6DF0 { float x; G1329P_004F6DF0_004F6DF0 y; int w;
  G1329E_004F6DF0_004F6DF0() : x(G1329g_00b21ae8_004F6DF0), y(G1329g_00b21ae8_004F6DF0, G1329g_00b21ae8_004F6DF0) {} };
G1329E_004F6DF0_004F6DF0 *__cdecl G1329G_007D2A80_004F6DF0(G1329E_004F6DF0_004F6DF0 *a, G1329E_004F6DF0_004F6DF0 *b, G1329E_004F6DF0_004F6DF0 *c, const unsigned *p, int z);
struct G1329C_004F6DF0_004F6DF0 {
	G1329E_004F6DF0_004F6DF0 *b, *e;
	void Fill(G1329E_004F6DF0_004F6DF0 *pos, unsigned n, const G1329E_004F6DF0_004F6DF0 *v);
	void F(unsigned n);
};
#pragma code_seg(".text$004F6DF0")
void G1329C_004F6DF0_004F6DF0::F(unsigned n)
{
    G1329E_004F6DF0_004F6DF0 v;
    if (!(n >= (unsigned)(e - b)))
    {
        G1329E_004F6DF0_004F6DF0 * a_15 = b + n;
        e = G1329G_007D2A80_004F6DF0(e, e, a_15, &n, 0);
        return;
    }
    Fill(e, n - (e - b), &v);
}
#pragma code_seg()













