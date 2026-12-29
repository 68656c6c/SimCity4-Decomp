// flags: o1
// T2K_0089F538 font scaler: t2kstrm.c (InputStream_0089F538; names follow the public T2K_0089F538 source).
#include <setjmp.h>
#include <string.h>
#pragma intrinsic(memset)
typedef unsigned long uint32;
struct tsiMemObject_0089F538 {
	uint32 stamp1; long numPointers; long maxPointers; void **base; jmp_buf env;
	void *cache[7]; unsigned long cacheSize[7]; int cacheInUse[7]; long nextSlot; uint32 stamp2; uint32 stamp3;
};
void tsi_EmergencyShutDown(tsiMemObject_0089F538 *t);
struct T1Fnt_0089F538 { char pad_0xad[0x220]; long f220; };
struct sfntClass_0089F538 {
	void *dir;                      // +0
	char pad_0xad04[0x1c];
	T1Fnt_0089F538 *t1;                      // +0x20
	char pad_0x24[0x8c - 0x24];
	void *f8c;                      // +0x8c
	char pad_0x90[0xb0 - 0x90];
	long fb0;                       // +0xb0
	long pad_b4;
	long fb8;                       // +0xb8
	char pad_0xbc[0xd0 - 0xbc];
	long numGlyphs;                 // +0xd0
};
struct T2KAux_0089F538 { tsiMemObject_0089F538 *mem; long a, b, c; void *f10; };
struct T2K_0089F538;
struct T2K_0089F538 {
	unsigned long stamp1;           // +0
	tsiMemObject_0089F538 *mem;              // +4
	char pad_0xad08[0x10];
	T2KAux_0089F538 *f18;                    // +0x18
	char pad_0xad1c[8];
	long f24, f28, f2c;
	char pad_0xad30[0x10];
	void (*cb)(T2K_0089F538 *, long);        // +0x40
	long cbarg;                     // +0x44
	char pad_0xad48[8];
	void *f50;
	void *f54;
	char pad_0x58[0xcc - 0x58];
	long fcc;
	char pad_0xd0[0xe8 - 0xd0];
	long fe8;
	char pad_0xec[0x120 - 0xec];
	long f120;
	char pad_0x124[0x178 - 0x124];
	long f178;
	char pad_0xad17c[4];
	sfntClass_0089F538 *font;                // +0x180
	long f184;
	unsigned long stamp2;           // +0x188
};
unsigned short sfnt_CharToGlyph(sfntClass_0089F538 *t, unsigned short ch);
#pragma code_seg(".text$0089F538")
int T2K_HasGlyph(T2K_0089F538 *t, long code, unsigned long flags, int *errCode)
{
    long r = 1;
    *errCode = 0;
    if (flags & 8)
    {
        if (code < t->font->numGlyphs)
        {
            r = 1;
        }
    }
    else
    {
        *errCode = setjmp(t->mem->env);
        if (0 == *errCode)
        {
            sfntClass_0089F538 **pf = &t->font;
            if (sfnt_CharToGlyph(*pf, (unsigned short)code) == 0)
            {
                T1Fnt_0089F538 *t1 = (*pf)->t1;
                r = 0;
                T1Fnt_0089F538 * c_70 = t1;
                if (c_70 != 0)
                {
                    r = c_70->f220;
                }
            }
            else
            {
                r = 1;
            }
        }
        else
        {
            tsi_EmergencyShutDown(t->mem);
        }
    }
    return r;
}
#pragma code_seg()
