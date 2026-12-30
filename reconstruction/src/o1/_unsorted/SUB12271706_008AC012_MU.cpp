// flags: o1
// T2K font scaler: TrueType hinting interpreter, ISECT (names inferred).
// TrueType hinting interpreter: ISECT instruction handler (type and member names inferred).
struct Zone_008AC012 {
	int *curX;            // +0
	int *curY;            // +4
	int *orgX;            // +8
	int *orgY;            // +0xc
	short *orusX;         // +0x10
	short *orusY;         // +0x14
	unsigned char *flags; // +0x18
	short nContours;      // +0x1c
	short pad_0x1e;
	short *starts;        // +0x20
	short *ends;          // +0x24
	unsigned char *touch; // +0x28
};
struct Vec_008AC012 { unsigned short x, y; };
struct Exec_008AC012 {
	unsigned char *IP;     // +0
	int opcode;            // +4
	Zone_008AC012 *zp0, *zp1, *zp2; // +8
	Vec_008AC012 projVec;           // +0x14
	Vec_008AC012 freeVec;           // +0x18
	Vec_008AC012 dualVec;           // +0x1c
	int *args;             // +0x20, stack pointer of the interpreter
};
extern "C" {
int FixMul16_008AC012(int a, int b);              // 0x008A1C52
int FixDiv16_008AC012(int a, int b);              // 0x008A1D6C

// Moves a point to the intersection of line A (a0, a1) and line B (b0, b1). Pops a1, a0, b1, b0 and
// the point number (the TrueType instruction set calls the lines B and A). Parallel lines give the middle of the four end points.
#pragma code_seg(".text$008AC012")
void fnt_ISECT_008AC012(Exec_008AC012 *exc)
{
	int num, den, slope;
	int xa0, ya0, dxa, dya, xb0, yb0, dxb, dyb;
	Zone_008AC012 *zone = exc->zp0;
	int *sp = exc->args;
	int p1 = *--sp;
	int p0 = *--sp;
	xa0 = zone->curX[p0];
	dxa = zone->curX[p1] - xa0;
	ya0 = zone->curY[p0];
	dya = zone->curY[p1] - ya0;
	zone = exc->zp1;
	p1 = *--sp;
	p0 = *--sp;
	xb0 = zone->curX[p0];
	dxb = zone->curX[p1] - xb0;
	yb0 = zone->curY[p0];
	dyb = zone->curY[p1] - yb0;
	int pt = *--sp;
	exc->args = sp;
	exc->zp2->touch[pt] |= 3;
	int *outX = exc->zp2->curX, *outY = exc->zp2->curY;
	if (dya == 0) {
		if (dxb == 0) {
			outX[pt] = xb0;
			outY[pt] = ya0;
			return;
		}
		num = yb0 - ya0;
		den = -dyb;
	} else if (dxa == 0) {
		if (dyb == 0) {
			outX[pt] = xa0;
			outY[pt] = yb0;
			goto done; // not `return`: decides which of the equal store tails the compiler keeps
		}
		num = xb0 - xa0;
		den = -dxb;
	} else {
		int absDxa = dxa < 0 ? -dxa : dxa;
		int absDya = dya < 0 ? -dya : dya;
		if (absDxa > absDya) {
			slope = FixDiv16_008AC012(dya, dxa);
			num = (yb0 - ya0) - FixMul16_008AC012(xb0 - xa0, slope);
			den = FixMul16_008AC012(dxb, slope) - dyb;
		} else {
			slope = FixDiv16_008AC012(dxa, dya);
			num = FixMul16_008AC012(yb0 - ya0, slope) + (xa0 - xb0);
			den = dxb - FixMul16_008AC012(dyb, slope);
		}
	}
	if (den != 0) {
		int absNum = num < 0 ? -num : num;
		int absDen = den < 0 ? -den : den;
		if (absNum < absDen) {
			int t = FixDiv16_008AC012(num, den);
			outX[pt] = FixMul16_008AC012(dxb, t) + xb0;
			outY[pt] = FixMul16_008AC012(dyb, t) + yb0;
		} else if (num != 0) {
			int t = FixDiv16_008AC012(den, num);
			outX[pt] = FixDiv16_008AC012(dxb, t) + xb0;
			outY[pt] = FixDiv16_008AC012(dyb, t) + yb0;
		} else {
			outX[pt] = xb0;
			outY[pt] = yb0;
		}
	} else {
		outX[pt] = ((dxb >> 1) + xb0 + (dxa >> 1) + xa0) >> 1;
		outY[pt] = ((dyb >> 1) + yb0 + (dya >> 1) + ya0) >> 1;
	}
done:;
}
#pragma code_seg()
}
// submitted: alfrothull; model claude-opus-5-6
