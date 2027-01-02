struct PV_006E14D0_006E14D0 { int* p; int b; int c; };
extern "C" char __cdecl FUN_005ff510_006E14D0(void *props, unsigned int key, void *out);
void RZSTLFree(void *block);
struct PO_006E14D0_006E14D0 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void* GetProps(); };
struct PH_006E14D0_006E14D0 { int GetPoliceStationArrestCount(PO_006E14D0_006E14D0* o); };
#pragma code_seg(".text$006E14D0")
int PH_006E14D0_006E14D0::GetPoliceStationArrestCount(PO_006E14D0_006E14D0* o)
{
    int r = 0;
    PV_006E14D0_006E14D0 v;
    v.p = 0;
    v.b = 0;
    v.c = 0;
    if (FUN_005ff510_006E14D0(o->GetProps(), 0x8a70a0b9, &v))
        r = v.p[1];
    if (v.p)
        RZSTLFree(v.p);
    return r;
}
#pragma code_seg()



