// flags: od
// RZMeasureCpuSpeedEx (name from the integrated caller 00891552): the catch(...) funclet is 0089300C
// (part of this function), the continuation is 00893021.
#include <windows.h>
#include <string.h>
struct cCpuSample_00892EA0 { unsigned cycles; unsigned elapsed; unsigned mhzRaw; unsigned mhz; };
unsigned short RZGetCpuClass_00892EA0();        // 0x892B50 (bit 15: not a genuine Intel CPU, low bits: class)
unsigned RZGetCpuFeatures_00892EA0();           // 0x892C50 (inferred name)
cCpuSample_00892EA0 RZMeasureCpuSpeedRdtsc_00892EA0();   // 0x893060 (inferred name)
cCpuSample_00892EA0 RZMeasureCpuSpeedLoop_00892EA0(int cycles); // 0x893280 (inferred name)
extern int g_bsfClocksByCpuClass_00892EA0[12];  // 0xAC53CC clocks of one BSF instruction (inferred name)
#pragma intrinsic(memset)
#pragma code_seg(".text$00892EA0")
cCpuSample_00892EA0 RZMeasureCpuSpeedEx_00892EA0(int bsfClocks)
{
    cCpuSample_00892EA0 result;
    try {
        int loopCycles = 0;
        unsigned short level = RZGetCpuClass_00892EA0();
        unsigned features = RZGetCpuFeatures_00892EA0();
        bool nonIntel = (level & 0x8000) != 0;
        bool fromCaller = false;
        level &= ~0x8000;
        if (level >= 0xcu) level = 0xb;
        memset(&result, 0, sizeof result);
        if (bsfClocks <= 0) {
            loopCycles = g_bsfClocksByCpuClass_00892EA0[level] * 4000;
        } else {
            if (bsfClocks > 0x96) bsfClocks = 0x96;
            loopCycles = bsfClocks * 4000;
            fromCaller = true;
        }
        if ((features & 0x10) && !fromCaller)
            return RZMeasureCpuSpeedRdtsc_00892EA0();
        if (level >= 3 || nonIntel)
            return RZMeasureCpuSpeedLoop_00892EA0(loopCycles);
    } catch (...) {
        SetThreadPriority(GetCurrentThread(), 0);
    }
    return result;
}
#pragma code_seg()
// submitted: alfrothull; model claude-opus-5-6
