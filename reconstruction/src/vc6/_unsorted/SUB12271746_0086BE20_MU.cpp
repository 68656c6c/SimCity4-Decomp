// flags: vc6 /Og /Oi /Ot /Oy /Ob1 /Gs /GF /MT /Zl
struct Ramp_0086BE20 { int current; int target; };
struct Em_0086BE20 {
	unsigned char on;
	unsigned char b1;
	char pad_0x2[2];
	float level[4];			// +0x04, one per output channel
	float targetLevel[4];	// +0x14
	Ramp_0086BE20 ramp_0x24;			// +0x24
	int f2c;
	void *list;
	char pad_0x34[0x1c];
};
struct MG_0086BE20 { char x; unsigned char channels; };
extern Em_0086BE20 *g_b52a78_0086BE20;
extern MG_0086BE20 g_b52884_0086BE20;
#pragma code_seg(".text$0086BE20")
void G127_Reset_0086BE20_0086BE20(int i)
{
	Em_0086BE20 *e = &g_b52a78_0086BE20[i];
	Ramp_0086BE20 *ramp = &e->ramp_0x24;
	int j;
	e->f2c = 0;
	e->b1 = 0;
	ramp->current = ramp->target;
	for (j = 0; j < g_b52884_0086BE20.channels; j++)
		e->level[j] = e->targetLevel[j];
	e->on = 2;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
