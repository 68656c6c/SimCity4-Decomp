struct O227_004C67F0 {
    virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void vfn_0xc(); virtual void vfn_0x10();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Get(int* out);
};
bool __cdecl G227_004C5280(int a, int b, int c, int d, int e);

#pragma code_seg(".text$004C67F0")
bool __cdecl F227_004C67F0(int a, int b, int c, O227_004C67F0* p)
{
    if (p) {
        int v[4];
        p->Get(v);
        return G227_004C5280(a, b, c, v[0], v[1]);
    }
    return false;
}
#pragma code_seg()
