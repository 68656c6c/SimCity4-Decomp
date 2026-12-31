#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
struct X_4A27_004A27C0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void F4();
    virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58(); virtual void vfn_0x5c(); virtual void vfn_0x60();
    virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c(); virtual void vfn_0x70();
    virtual void vfn_0x74(); virtual void vfn_0x78(); virtual void vfn_0x7c();
    virtual char F32(int); };
struct Vec_4A27_004A27C0 { X_4A27_004A27C0** b; X_4A27_004A27C0** e; X_4A27_004A27C0** c; };
struct PV_4A27_004A27C0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); Vec_4A27_004A27C0 vec; };
struct L_4A27_004A27C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual char F6(unsigned, int, PV_4A27_004A27C0**);
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void F17(unsigned, int); };
struct P_4A27_004A27C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual L_4A27_004A27C0* F6(); };
struct M_4A27_004A27C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50();
    virtual void F21(X_4A27_004A27C0*, int, int); };
extern "C" void* __cdecl memmove(void*, const void*, unsigned int);
struct T_4A27_004A27C0 { char p[0x14]; M_4A27_004A27C0* m14; char RemoveBuildingProp(P_4A27_004A27C0* p, X_4A27_004A27C0* x); };
#pragma code_seg(".text$004A27C0")
char T_4A27_004A27C0::RemoveBuildingProp(P_4A27_004A27C0* p, X_4A27_004A27C0* x)
{
    char r = 0;
    L_4A27_004A27C0* l = p->F6();
    if (l)
    {
        PV_4A27_004A27C0* v;
        if (l->F6(0xa8322b7f, 1, &v))
        {
            Vec_4A27_004A27C0& vec = v->vec;
            X_4A27_004A27C0** end = vec.e;
            for (X_4A27_004A27C0** it = vec.b; it != end; ++it)
            {
                if (*it == x)
                {
                    if (m14 && x->F32(1))
                    {
                        m14->F21(x, 0, 0);
                    }
                    x->F4();
                    X_4A27_004A27C0** nx = it + 1;
                    if (vec.e != nx)
                    {
                        memmove(it, nx, (char*)vec.e - (char*)nx);
                    }
                    vec.e--;
                    r = 1;
                    break;
                }
            }
            v->Release();
            if (vec.b == vec.e)
            {
                l->F17(0xa8322b7f, 0);
            }
        }
    }
    return r;
}
#pragma code_seg()

