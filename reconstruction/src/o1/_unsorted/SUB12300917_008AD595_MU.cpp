// flags: o1
// Font hinting interpreter, "measure distance" instruction: pops two point numbers and pushes the distance
// between them, either from the unscaled outline (scaled afterwards) or from the current positions.
// (Names are inferred.)
struct sExec_008AD595;
struct sFontScale_008AD595;
typedef int (*tProjectFn)(sExec_008AD595 *, int dx, int dy);
typedef int (*tScaleFn)(sFontScale_008AD595 *, int distance);

// one set of points
struct sZone_008AD595
{
	int *curX;     // +0x00
	int *curY;     // +0x04
	int *orgX;     // +0x08
	int *orgY;     // +0x0C
	short *orusX;  // +0x10, unscaled outline
	short *orusY;  // +0x14
};

struct sFontScale_008AD595
{
	char pad_0x00[0x98];
	tScaleFn scale;   // +0x98
};

struct sExec_008AD595
{
	unsigned char *ip;         // +0x00
	int opcode;                // +0x04
	sZone_008AD595 *zp0;                // +0x08
	sZone_008AD595 *zp1;                // +0x0C
	sZone_008AD595 *zp2;                // +0x10
	char pad_0x14[0xC];
	int *stackTop;             // +0x20
	sZone_008AD595 *zones;              // +0x24
	sFontScale_008AD595 *fontScale;     // +0x28
	char pad_0x2c[0x1C];
	tProjectFn project;        // +0x48
	tProjectFn dualProject;    // +0x4C
};

#pragma code_seg(".text$008AD595")
void Ins_MD_008AD595(sExec_008AD595 *exec)
{
	sFontScale_008AD595 *fontScale = exec->fontScale;
	int *top = exec->stackTop;
	int point2 = *--top;
	int point1 = *--top;
	int distance;
	// codegen-only: minus 1, as in the binary; true for an even opcode
	if ((exec->opcode - 1) & 1)
	{
		distance = exec->dualProject(exec, exec->zp0->orusX[point1] - exec->zp1->orusX[point2],
			exec->zp0->orusY[point1] - exec->zp1->orusY[point2]);
		distance = fontScale->scale(fontScale, distance);
	}
	else
	{
		distance = exec->project(exec, exec->zp0->curX[point1] - exec->zp1->curX[point2],
			exec->zp0->curY[point1] - exec->zp1->curY[point2]);
	}
	*top++ = distance;
	exec->stackTop = top;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
