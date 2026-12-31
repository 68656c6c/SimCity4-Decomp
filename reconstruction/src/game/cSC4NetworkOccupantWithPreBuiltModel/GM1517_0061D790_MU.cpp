#include "cS3DVector3.h"

typedef unsigned long long ulonglong_0061D790;
typedef signed char sbyte_0061D790;
typedef int code(...);
 typedef unsigned short wchar_t;

/* mac: cSC4NetworkOccupant::GetPathInfo (mac 00132da0, const) */

template <int N> struct Idx_D790_0061D790 {};
template <int N> struct Fill_D790_0061D790 : Fill_D790_0061D790<N - 1> { virtual void f(Idx_D790_0061D790<N>) = 0; };
template <> struct Fill_D790_0061D790<0> {};
struct F75_D790_0061D790 : Fill_D790_0061D790<75> { virtual void GetPosition(cS3DVector3 *) = 0; };
struct Occ_D790_0061D790 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual bool HasFlag_0061D790(unsigned) = 0;
    void GetPosition(cS3DVector3 *v) { ((F75_D790_0061D790 *)this)->GetPosition(v); }
    char pad_0x4[0x184 - 4];
    float a0, a1, a2, b0, b1, b2;
    float Height(float x, float z);
};
#pragma code_seg(".text$0061D790")
float Occ_D790_0061D790::Height(float x, float z)
{
    cS3DVector3 o;
    GetPosition(&o);
    x -= o.x;
    z -= o.z;
    float s = HasFlag_0061D790(0x1000000) ? x + z : x - z;
    if (s < 0.0f)
        return x * a0 + z * a1 + a2 + o.y;
    return x * b0 + z * b1 + b2 + o.y;
}
#pragma code_seg()




