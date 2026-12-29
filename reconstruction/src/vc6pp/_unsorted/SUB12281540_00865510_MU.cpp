// flags: vc6pp
struct Grp_00865510 { short count; char pad[30]; };
struct Bank_00865510 { char p0[0xe]; short nslots; char p10[8]; Grp_00865510 *grps; };
extern Bank_00865510 *g_b508a0_00865510;
extern int *g_b508ac_00865510;
extern int g_b50898_00865510;
extern unsigned char g_b50a78_00865510;
int FUN_00865a00_00865510(int n, int a, int id);
int FUN_00865880_00865510(int x, int n, int i, int id);
void FUN_00865740_00865510(int i, int x);
void FUN_00865c20_00865510(int a);
#pragma code_seg(".text$00865510")
int FUN_00865510(int *p)
{
	int res = -8;
	int n = p[0];
	int *q = p + 1;
	if (!g_b50a78_00865510)
		return -10;
	int id = g_b50898_00865510++;
	if (g_b50898_00865510 < 0)
		g_b50898_00865510 = 0;
	int h = FUN_00865a00_00865510(n, 0, id);
	for (int i = 0; i < g_b508a0_00865510->grps[n].count; i++) {
		if (!FUN_00865880_00865510(*q, n, i, id))
			res = 0;
		q++;
	}
	if (h >= 0) {
		for (int j = 0; j < g_b508a0_00865510->nslots; j++)
			FUN_00865740_00865510(j, g_b508ac_00865510[j]);
	} else if (res < 0)
		id = h;
	FUN_00865c20_00865510(1);
	return id;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
