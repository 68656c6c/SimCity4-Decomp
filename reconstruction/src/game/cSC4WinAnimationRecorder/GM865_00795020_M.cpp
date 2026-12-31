#include "cRZTimer.h"
void* __cdecl Alloc4(unsigned n);
void __cdecl Free4(void* p);
struct S4 {
    void* vt; char* b; char* e; char* c; int z;
    __forceinline S4() { b = 0; e = 0; c = 0; b = (char*)Alloc4(8); e = b; c = b + 8; *b = 0; vt = (void*)0xa80810; z = 0; }
    S4(const char* s);
    __forceinline ~S4() { vt = (void*)0xa80810; if (b) Free4(b); }
    void __cdecl Sprintf(const char* fmt, ...);
};
struct D4 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void Set(S4*); };
struct cSC4WinAnimationRecorder_00795020 { char pad_u1[0xdc]; D4* d; char pad_0xe0[0x1c4 - 0xe0]; int cnt; char pad_0x1c8[0x1f0 - 0x1c8]; cRZTimer t; void UpdateStatusText(); };
#pragma code_seg(".text$00795020")
void cSC4WinAnimationRecorder_00795020::UpdateStatusText()
{
    if (t.IsTimerRunning())
    {
        S4 s;
        s.Sprintf("Status: Recording.\nFrame count: %d", cnt);
        d->Set(&s);
    }
    else
    {
        d->Set(&S4("Status: Stopped.\nFrame count: 0"));
    }
}
#pragma code_seg()





