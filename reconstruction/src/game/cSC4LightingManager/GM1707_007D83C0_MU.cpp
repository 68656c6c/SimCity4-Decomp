// 007D83C0: lightmap colour lookup; FP1 V2 (2x2 * V2 by value), named Col result, byte pointer into c, float-arg round helper.
#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
#include "cS3DVector2.h"

extern "C" double fabs(double);
#pragma intrinsic(fabs)

#ifndef VP_
#define VP_(a,b) a##b
#endif
extern char DAT_00b0dc54_007D83C0;
struct Col_D83_007D83C0 { float r, g, b; Col_D83_007D83C0() {} Col_D83_007D83C0(float a, float c, float d) : r(a), g(c), b(d) {} Col_D83_007D83C0(const Col_D83_007D83C0& o) : r(o.r), g(o.g), b(o.b) {} };
struct Img_D83_007D83C0 { char pad_u1[0xc]; unsigned int w, h; };
struct Buf_D83_007D83C0 { unsigned int* data; char pad_u2[0x10]; unsigned int stride; };
extern const float DAT_00abb4f8_007D83C0;
__forceinline unsigned int FF_D83_007D83C0(float f) { float t = (f - 0.5f) + DAT_00abb4f8_007D83C0; unsigned int i = *(int*)&t - 0x4B400000; unsigned int j = i + 1; if (f == (float)(int)j) i = j; return i; }
struct M2_D83_007D83C0 { float a, b, c, d; cS3DVector2 operator*(const cS3DVector2& v) const { return cS3DVector2(a * v.x + b * v.y, c * v.x + d * v.y); } };
struct LM_D83_007D83C0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual Col_D83_007D83C0 Def_007D83C0(const cS3DVector3* p);
    char pad_0x4[0x7c - 4]; M2_D83_007D83C0 m; char pad_0x8c[0xc4 - 0x8c]; Img_D83_007D83C0* img; Buf_D83_007D83C0* buf;
    Col_D83_007D83C0 Get(const cS3DVector3* p);
};
#pragma code_seg(".text$007D83C0")
Col_D83_007D83C0 LM_D83_007D83C0::Get(const cS3DVector3* p)
{
    if (DAT_00b0dc54_007D83C0 && img) {
        unsigned int h = img->h;
        cS3DVector2 q(p->x, p->z);
        unsigned int w = img->w;
        cS3DVector2 uv = m * q;
        unsigned int ix = FF_D83_007D83C0((uv.x + 1.0) * w * 0.5);
        unsigned int iz = FF_D83_007D83C0((uv.y + 1.0) * h * 0.5);
        if (ix >= w) ix = w - 1;
        if (iz >= h) iz = h - 1;
        unsigned int c = buf->data[buf->stride * iz + ix];
        unsigned char* cb = (unsigned char*)&c;
        Col_D83_007D83C0 r(cb[2] * 0.003921569f, cb[1] * 0.003921569f, cb[0] * 0.003921569f);
        return r;
    }
    return Def_007D83C0(p);
}
#pragma code_seg()
