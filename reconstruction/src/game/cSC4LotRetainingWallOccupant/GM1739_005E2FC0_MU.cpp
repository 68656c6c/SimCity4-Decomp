//@@block 005E2FC0
struct O { virtual int vfn_0x0(); virtual int vfn_0x4(); virtual int vfn_0x8(); virtual int s3(); virtual int vfn_0x10(); virtual int vfn_0x14(); virtual int vfn_0x18(); virtual int vfn_0x1c(); virtual int vfn_0x20(); virtual int vfn_0x24(); virtual int vfn_0x28(); virtual int vfn_0x2c(); virtual int vfn_0x30(); virtual int vfn_0x34(); virtual int vfn_0x38(); virtual int vfn_0x3c(); virtual int vfn_0x40(); virtual int vfn_0x44(); virtual int vfn_0x48(); virtual int vfn_0x4c(); virtual int vfn_0x50(); virtual int vfn_0x54(); virtual int vfn_0x58(); virtual int vfn_0x5c(); virtual int vfn_0x60(); virtual int vfn_0x64(); virtual int vfn_0x68(); virtual int vfn_0x6c(); virtual int vfn_0x70(); virtual int vfn_0x74(); virtual int vfn_0x78(); };
struct U { virtual bool QI(unsigned id, void** out); virtual void AddRef(); virtual void Release(); virtual O* s3(); };
struct L { virtual int vfn_0x0(); virtual int vfn_0x4(); virtual int vfn_0x8(); virtual int s3(); virtual void Enum(U** arr, unsigned* n); };
#pragma code_seg(".text$005E2FC0")
struct QR_2FC0_005E2FC0 { U *p; QR_2FC0_005E2FC0() : p(0) {} ~QR_2FC0_005E2FC0() { if (p) p->Release(); } };
inline U *Get_2FC0_005E2FC0(U *src) { QR_2FC0_005E2FC0 q; src->QI(0xa9e2831e, (void**)&q.p); U *c = q.p; if (c) c->AddRef(); return c; }
bool __cdecl FUN_005e2fc0_005E2FC0(L* p, int val, O** out)
{
    unsigned n = 16;
    U* arr[16];
    p->Enum(arr, &n);
    for (unsigned i = 0; i < n; i++)
    {
        U* c = Get_2FC0_005E2FC0(arr[i]);
        if (c)
        {
            O* o = c->s3();
            *out = o;
            if (*((char*)o + 0x78) == val)
            {
                o->vfn_0x4();
                c->Release();
                return true;
            }
            c->Release();
        }
    }
    return false;
}
#pragma code_seg()


