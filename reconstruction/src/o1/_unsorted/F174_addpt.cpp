// flags: o1
// T2K font scaler: t2kstrm.c (InputStream; names follow the public T2K source).
#include <setjmp.h>
#include <string.h>
#pragma intrinsic(memset)
typedef unsigned long uint32;
struct tsiMemObject {
	uint32 stamp1; long numPointers; long maxPointers; void **base; jmp_buf env;
	void *cache[7]; unsigned long cacheSize[7]; int cacheInUse[7]; long nextSlot; uint32 stamp2; uint32 stamp3;
};
void tsi_DeAllocMem(tsiMemObject *t, void *p);

struct GlyphP {
	tsiMemObject *mem;     // +0
	char pad_u1[4];
	int maxPts;            // +8
	char pad_0xc[0x38 - 0xc];
	short nPts;            // +0x38
	char pad_0x3a[0x44 - 0x3a];
	short *x;              // +0x44
	short *y;              // +0x48
	unsigned char *on;     // +0x4c
	void *block;           // +0x50
};
extern "C" void Zone_Alloc(GlyphP *g, int n);   // 8A2C3A
#pragma code_seg(".text$008A2CFB")
void AddPt(GlyphP *g, short x, short y, unsigned char on)
{
	int k;
	if (g->nPts >= g->maxPts) {
		void *oldBlock = g->block;
		unsigned char *oldOn = g->on;
		short *oldY = g->y;
		short *oldX = g->x;
		int n;
		Zone_Alloc(g, g->maxPts + (g->maxPts >> 1) + 0x20);
		n = g->nPts + 4;
		{ short *nx = g->x, *ny = g->y; unsigned char *no = g->on; int i;
		for (i = 0; i < n; i++) { nx[i] = oldX[i]; ny[i] = oldY[i]; no[i] = oldOn[i]; } }
		if (oldBlock == g->mem->cache[1])
			g->mem->cacheInUse[1] = 1;
		else
			tsi_DeAllocMem(g->mem, oldBlock);
	}
	k = g->nPts;
	g->x[k] = x;
	g->y[k] = y;
	g->on[k] = on;
	g->nPts = k + 1;
}
#pragma code_seg()
