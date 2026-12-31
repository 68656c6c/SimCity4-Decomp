#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern "C" __declspec(dllimport) int __stdcall GetSystemMetrics_004B7EF0(int);
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState_004B7EF0(int);
extern "C" int __cdecl abs(int);
extern "C" double __stdcall sqrt(double);
extern "C" double __cdecl atan(double);
#pragma intrinsic(abs, sqrt, atan)
__forceinline const float& G1002h_Min_004B7EF0(const float& a, const float& b) { return b < a ? b : a; }
__forceinline float G_sqrtf_004B7EF0(float x) { return (float)sqrt((double)x); }
template <class T> struct W_prmw_004B7EF0 { T v; W_prmw_004B7EF0() {} W_prmw_004B7EF0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_004B7EF0 &operator=(T x) { v = x; return *this; } };
struct G1002h_Cam_004B7EF0 { V16 V16 V1 virtual void Scroll(bool, float, float); };
struct G1002h_Ctl_004B7EF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void SetCursor(unsigned);
    virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c(); virtual void vfn_0x30();
    virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
    virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual bool Base(int, int, unsigned);
    char pad_0x4[0x10 - 4]; W_prmw_004B7EF0<long> cursor; char pad_u1[8]; G1002h_Cam_004B7EF0* cam; char pad_u2[8];
    int cx, cz; float sx, sz; W_prmw_004B7EF0<unsigned char> moved; char pad_u3[6]; unsigned lo, hi;
    unsigned char OnMouseMove(int x, int z, unsigned keys);
};
#pragma code_seg(".text$004B7EF0")
unsigned char G1002h_Ctl_004B7EF0::OnMouseMove(int x, int z, unsigned keys)
{
    long dz;
    G1002h_Cam_004B7EF0 *c_322;
    G1002h_Cam_004B7EF0 *c_262;
    G1002h_Cam_004B7EF0 *c_290;
    double a_214;
    bool bz;
    bool bx2;
    double a_273;
    double a_228;
    unsigned adx;
    bool bx;
    float ang;
    bool active;
    if (GetAsyncKeyState_004B7EF0(GetSystemMetrics_004B7EF0(0x17) ? 1 : 2) == 0)
    {
        return Base(x, z, keys);
    }
    {
        long dx = -((cx - x) / 2);
        {
            dz = -((cz - z) / 2);
            {
                bool bz2;
                adx = abs(dx);
                bx = adx > hi;
                keys = (unsigned)(abs(dz));
                {
                    bz = keys > hi;
                    bx2 = adx > lo;
                    bz2 = keys > lo;
                    if (bx)
                    {
                        sx = dx > 0 ? (float)hi : -(float)hi;
                    }
                    if (bz)
                    {
                        sz = 0 < dz ? (float)hi : -(float)hi;
                    }
                    if (((((bx2)))) && (((bx == 0))))
                    {
                        sx = (float)dx;
                    }
                    if (((((bz2)))) && (0 == bz))
                    {
                        sz = (float)dz;
                    }
                    if ((bx == 0))
                    {
                        if (((((((!bx2)))))))
                        {
                            sx = 0.0f;
                        }
                    }
                    if ((0 == bz))
                    {
                        if (!(bz2 != 0))
                        {
                            sz = 0.0;
                        }
                    }
                    x = (int)((int)lo);
                    if (bx != 0 || bx2 || bz != 0 || bz2)
                    {
                        if (dz >= x)
                        {
                            if (dx >= x)
                            {
                                z = 0x22a676a0;
                            }
                            else
                            {
                                if (dx <= -x)
                                {
                                    z = 0xa2a67698;
                                }
                                else
                                {
                                    z = 0x62a6769b;
                                }
                            }
                        }
                        else
                        {
                            if (dz <= -x) { if (dx >= x) z = 0x82a676a8; else if (dx <= -x) z = 0x02a67691; else z = 0x62a67606; }
   else { if (dx >= x) z = 0xc2a676a4; else if (dx <= -x) z = 0x62a67694; else z = 0xc2a676ac; }
                        }
                    }
                    else
                    {
                        z = 0xc2a676ac;
                        if (z == cursor == 0)
                        {
                            SetCursor(z);
                        }
                    }
                }
            }
            if (((((moved == 0)))))
            {
                if (((0xc2a676ac != z)))
                {
                    moved = 1;
                }
            }
            if (cursor != z)
            {
                SetCursor(z);
            }
            {
                active = false; float one = 1.0f; float fdx = (float)dx;
                {
                    
                    {
                         a_214 = (float)(dz * dz) + fdx * fdx;
 float len = (float)sqrt(a_214); float spd = len / (float)(hi - lo);
                                                float spd_ip8 = G1002h_Min_004B7EF0(spd, one);
                        ang = 0.0f;
                        if (0xc2a676ac == z == 0)
                        {
                            if (dx > 0)
                            {
                                if (dz < 0) ang = (float)atan(dz / fdx); else if (dz > 0) ang = (float)atan(dz / fdx); else ang = 0.0f;
                            }
                            else
                            {
                                if (0 > dx)
                                {
                                    if (dz < 0) ang = (float)atan(dz / fdx) + 3.1415927f; else if (dz > 0)
                                    {
                                        ang = (float)atan(dz / fdx) + 3.1415927f;
                                    }
                                    else
                                    {
                                        ang = 3.1415927f;
                                    }
                                }
                                else
                                {
                                    if (dz < 0)
                                    {
                                        ang = 4.712389f;
                                    }
                                    else
                                    {
                                        ang = 1.5707964;
                                    }
                                }
                            }
                            active = true;
                        }
                        cam->Scroll(active, ang, spd_ip8);
                    }
                }
            }
        }
    }
    return false;
}
#pragma code_seg()
