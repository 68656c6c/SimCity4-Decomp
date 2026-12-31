// Runs the asm kernels of sc4_mmx.h and the MMX function of sc4_asm.h against their portable versions on the real CPU.
// Built and run in the build container by `python tools/mmx_equiv.py --cpp` (exact flags,
// so SC4_SUPPORTS_MMX is defined and MulColor is the inline-asm kernel).
#include <stdio.h>
#include <math.h>
#include <string.h>
#include "sc4_asm.h"
#ifndef SC4_SUPPORTS_MMX
#error build with the exact flags (/DSC4_SUPPORTS_MMX)
#endif
unsigned __int64 g_sc4MmxRound = 0x0080008000800080ui64;

// The matrix of the MPEG audio filter (00407000): the asm here, the portable form in mmx_equiv_portable.cpp.
short evenRows[16][16], oddRows[16][16];
SC4_DEFINE_SYNTHESIS_MATRIX(SynthesisMatrixAsm, evenRows, oddRows)
extern "C" void SynthesisMatrixPortable(short *high, short *low, const short *bands);

static unsigned g_random = 2026;
static short Random16()
{
    g_random = g_random * 1103515245u + 12345u;
    return (short)(g_random >> 16);
}
static short EdgeValue()
{
    static const short edges[8] = { -32768, -32767, -1, 0, 1, 32767, 16384, -16384 };
    return edges[Random16() & 7];
}

// kind 0: random values, 1: edge values only, 2: both, 3: one value everywhere
static void Fill(short *values, int count, int kind)
{
    short same = EdgeValue();
    for (int i = 0; i < count; ++i)
        values[i] = kind == 0 || (kind == 2 && (Random16() & 1)) ? Random16() : kind == 3 ? same : EdgeValue();
}

// Both forms on the same memory: 64 shorts of input, then two outputs of 288 shorts with unused places between the
// values, compared as a whole. overlap: the input lies in the outputs (the game never does that).
static unsigned CompareSynthesis(unsigned runs, bool overlap)
{
    static __int64 memory[3][(64 + 288 + 288) / 4];
    unsigned bad = 0;
    for (unsigned run = 0; run < runs; ++run) {
        short *start = (short *)memory[0], *a = (short *)memory[1], *b = (short *)memory[2];
        Fill(start, 640, run & 3);
        int in = overlap ? (g_random >> 16) % 608 : (g_random >> 16) % 33;
        memcpy(a, start, sizeof memory[0]);
        memcpy(b, start, sizeof memory[0]);
        SynthesisMatrixAsm(a + 64, a + 352, a + in);
        SC4_EMMS();
        SynthesisMatrixPortable(b + 64, b + 352, b + in);
        if (memcmp(a, b, sizeof memory[0]) && bad++ < 5)
            printf("SynthesisMatrix: run %u differs\n", run);
    }
    return bad;
}

static unsigned TestSynthesisMatrix()
{
    unsigned bad = 0, single = 0, tables = 0;
    int i, k;
    for (k = 0; k < 32; ++k)
        for (i = 0; i < 16; ++i)
            (k & 1 ? oddRows : evenRows)[k / 2][i] = (short)(16384 * cos(3.14159265358979323846 / 64 * (2 * i + 1) * k) + 0.5);
    // each input alone, all 65536 values: every product and the rounding of each value
    for (i = 0; i < 32; ++i)
        for (int v = -32768; v < 32768; ++v) {
            __declspec(align(8)) short bands[32];
            short x[2][512], y[2][512];
            memset(bands, 0, sizeof bands);
            memset(x, 0x55, sizeof x);
            memset(y, 0x55, sizeof y);
            bands[i] = (short)v;
            SynthesisMatrixAsm(x[0], x[1], bands);
            SC4_EMMS();
            SynthesisMatrixPortable(y[0], y[1], bands);
            single += memcmp(x, y, sizeof x) != 0;
        }
    printf("SynthesisMatrix: 32 x 65536 single inputs, %u mismatches\n", single);
    bad = CompareSynthesis(2000000, false);
    printf("SynthesisMatrix: 2000000 random and edge inputs, %u mismatches\n", bad);
    k = CompareSynthesis(500000, true);
    printf("SynthesisMatrix: 500000 inputs inside the outputs, %u mismatches\n", k);
    // other tables, with -32768: the products of pmaddwd wrap
    for (i = 0; i < 2000; ++i) {
        Fill(evenRows[0], 256, i & 3);
        Fill(oddRows[0], 256, i & 3);
        tables += CompareSynthesis(200, false);
    }
    printf("SynthesisMatrix: 2000 random tables x 200 inputs, %u mismatches\n", tables);
    return bad + single + k + tables;
}

int main()
{
    unsigned bad = 0, n = 0;
    for (int lane = 0; lane < 4; ++lane)
        for (unsigned s = 0; s < 256; ++s)
            for (unsigned c = 0; c < 256; ++c) {
                unsigned m = ~(0xFFu << (8 * lane));
                unsigned a = (0x5A3C96F1u & m) | (s << (8 * lane));
                unsigned b = (0xA5C3690Eu & m) | (c << (8 * lane));
                unsigned x = MulColor(a, b), y = Sc4MulColorPortable(a, b);
                ++n;
                if (x != y && bad++ < 5)
                    printf("MulColor(%08X,%08X): asm %08X portable %08X\n", a, b, x, y);
            }
    unsigned r = 12345;
    for (int i = 0; i < 1000000; ++i) {
        unsigned a = r = r * 1103515245u + 12345u, b = r = r * 1103515245u + 12345u;
        a ^= a >> 7; b ^= b << 9;
        ++n;
        if (MulColor(a, b) != Sc4MulColorPortable(a, b) && bad++ < 5)
            printf("MulColor(%08X,%08X) differs\n", a, b);
    }
    SC4_EMMS();
    printf("MulColor: %u cases, %u mismatches\n", n, bad);
    bad += TestSynthesisMatrix();
    if (!bad)
        printf("ALL OK\n");
    return bad != 0;
}
