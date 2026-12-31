struct Key4E_004E6D20 { unsigned t; unsigned g; int i; Key4E_004E6D20(unsigned tt, unsigned gg, int ii) : t(tt), g(gg), i(ii) {} };
extern void* g_vt_a80810_004E6D20[];
void *RZSTLAlloc(unsigned size);
void RZSTLFree(void *block);
struct RZS4E_004E6D20 {
    void* vt; char* b; char* e; char* c; int rc;
    __forceinline RZS4E_004E6D20() { b = 0; e = 0; c = 0; char* p = (char*)RZSTLAlloc(8); b = p; e = p; c = p + 8; *p = 0; vt = g_vt_a80810_004E6D20; rc = 0; }
    __forceinline ~RZS4E_004E6D20() { vt = g_vt_a80810_004E6D20; if (b) RZSTLFree(b); }
    void __stdcall Sprintf(const char* fmt, ...);
};
struct C4E_004E6D20 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual bool Load(Key4E_004E6D20* k); char unknown_0x04[0x1d0]; unsigned* fb; unsigned* fe; void LoadFreshnessScore(); };
#pragma code_seg(".text$004E6D20")
void C4E_004E6D20::LoadFreshnessScore()
{
    int n = (unsigned)(fe - fb) / 2;
    for (int i = 0; i < n; ++i)
    {
        Key4E_004E6D20 k(0x2026960b, fb[i * 2], fb[i * 2 + 1]);
        if (!Load(&k))
        {
            RZS4E_004E6D20 s;
            s.Sprintf("Error : cSC4AudioAmbienceLayer::_LoadFreshnessScore : Failed to load freshness score %08x:%08x:%08x\n", k.t, k.g, k.i);
        }
    }
}
#pragma code_seg()
