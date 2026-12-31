struct K_Xf { unsigned char f0, f1; float m[9]; float t[3]; float s; };
struct K_Src {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20();
    virtual void GetXf(K_Xf*); };
struct K_List { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual unsigned Count(); virtual void vfn_0x10(); virtual int Get(unsigned); };
bool __cdecl FUN_007f91c0(int a, int mesh, K_Xf* x);
#pragma code_seg(".text$007F9A40")
bool MeshPickAll(int a, K_Src* src, K_List* l)
{
    bool hit = false;
    unsigned i = 0;
    unsigned n = l->Count();
    for (; i < n; i++) {
        int mesh = l->Get(i);
        K_Xf x;
        x.m[0] = 1.0f; x.m[3] = 0.0f; x.m[6] = 0.0f;
        x.m[1] = 0.0f; x.m[4] = 1.0f; x.m[7] = 0.0f;
        x.m[2] = 0.0f; x.m[5] = 0.0f; x.m[8] = 1.0f;
        x.s = 1.0f;
        x.t[0] = 0.0f; x.t[1] = 0.0f; x.t[2] = 0.0f;
        x.f1 = 0;
        x.f0 = 0;
        src->GetXf(&x);
        if (FUN_007f91c0(a, mesh, &x))
            hit = true;
    }
    return hit;
}
#pragma code_seg()







