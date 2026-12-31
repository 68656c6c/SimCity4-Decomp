// flags: o1
#include <limits.h>
#include "cRZRandom.h"
extern cRZRandom DAT_00b62880_00A79212_00A79212;
extern unsigned DAT_00b62888_00A79212_00A79212;
#pragma code_seg(".text$00A79212")
void InitializeRandom_00A79212_00A79212()
{
    DAT_00b62880_00A79212_00A79212.Seed(UINT_MAX);
    DAT_00b62888_00A79212_00A79212 = 0;
}
