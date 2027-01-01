// flags: icl /Od
#include "EAMad.h"
using namespace nEAMad;
#pragma code_seg(".text$00823F78")
void nEAMad::BuildTables()
{
    int i, v, len, entry, start, count, j;
    for (i = -128; i < 127; i++) {
        v = i;
        if (v < -64)
            v = -64;
        else if (v > 63)
            v = 63;
        gClampTable[(unsigned char)i] = (unsigned char)(v + 64);
    }
    gVlcTable[0] = 15;
    for (i = 1; i < 8; i++)
        gVlcTable[i] = 0x1f;
    for (i = 0; i < 8; i++)
        gVlcTable[i + 8] = 0x2f;
    for (i = 0; i < 128; i++)
        gVlcTable[i + 256] = 0x3f;
    for (i = 1; i < 0x5f; i++) {
        len = gVlcCodes1[i * 4];
        v = gVlcCodes1[i * 4 + 1];
        entry = gVlcCodes1[i * 4 + 3];
        if (entry & 0xfc00) {
            start = entry >> 7;
            count = 1 << (9 - len);
            v = ((v & 0x3ff) << 22) | ((v & 0xfc00) << 6) | len;
            for (j = 0; j < count; j++)
                gVlcTable[start + j] = v;
        } else {
            start = entry >> 2;
            count = 1 << (8 - (len - 6));
            v = ((v & 0x3ff) << 22) | ((v & 0xfc00) << 6) | (len - 6);
            for (j = 0; j < count; j++)
                gVlcTableAfter6[start + j] = v;
        }
    }
    for (i = 0; i < 128; i++) {
        len = gVlcCodes2[i * 4] + 8;
        v = gVlcCodes2[i * 4 + 1];
        entry = gVlcCodes2[i * 4 + 3];
        if (!(entry & 0x8000)) {
            start = entry >> 7;
            count = 1 << (8 - (len - 9));
            v = ((v & 0x3ff) << 22) | ((v & 0xfc00) << 6) | (len - 9);
            for (j = 0; j < count; j++)
                gVlcTableAfter9[start + j] = v;
        } else {
            start = entry >> 10;
            count = 1 << (8 - (len - 6));
            v = ((v & 0x3ff) << 22) | ((v & 0xfc00) << 6) | (len - 6);
            for (j = 0; j < count; j++)
                gVlcTableAfter6[start + j] = v;
        }
    }
    for (i = 0; i < 32; i++)
        gMotionVlcTable[i] = 1;
    for (i = 0; i < 16; i++)
        gMotionVlcTable[i + 32] = ((i + 1) << 22) | 6;
    for (i = 0; i < 16; i++)
        gMotionVlcTable[i + 48] = ((i - 16) << 22) | 6;
    gTablesBuilt = 1;
}
#pragma code_seg()
