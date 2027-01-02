#include "gzcom.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
typedef unsigned int u32;
void Free_4A6(void*);
struct SStr_4A6 { char* b; char* e; char* c; void init(const char*, const char*, void*); void appendR(const char*, const char*, void*); };
struct Tmp_4A6 { char* b; char* e; char* c; __forceinline ~Tmp_4A6() { if (b) Free_4A6(b); } };
Tmp_4A6 Plus_4A6(const SStr_4A6& a, char c);
Tmp_4A6 Plus_4A6(const Tmp_4A6& a, const char* s);
struct RZ_4A6 { u32 vt; SStr_4A6 s; u32 m10;
  __forceinline RZ_4A6(const char* f, const char* l, void* a) { s.b = 0; s.e = 0; s.c = 0; s.init(f, l, a); vt = 0xa80810; m10 = 0; }
  __forceinline ~RZ_4A6() { vt = 0xa80810; if (s.b) Free_4A6(s.b); } };
struct VtB_4A6 { u32 vt; };
struct RZD_4A6 : VtB_4A6, SStr_4A6 { };
__forceinline SStr_4A6* AsStd_4A6(RZ_4A6* r) { return (RZD_4A6*)r; }
__forceinline void AppendT_4A6(SStr_4A6& s, const Tmp_4A6& t, void* a) { s.appendR(t.b, t.e, a); }
struct SLBuf_4A6 { u32 m0; cIGZUnknown* p; char unknown_0x08[0x28]; SLBuf_4A6(RZ_4A6*, int, int); SLBuf_4A6(u32, u32, u32, int, int); ~SLBuf_4A6(); };
struct IDir_4A6 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual char* Data(); virtual int Len(); };
struct IDirH_4A6 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual IDir_4A6* Get(); };
struct IApp_4A6 { V16 V16 V1 V1 virtual IDirH_4A6* Dirs(); };
extern IApp_4A6* g_b43c94_4A6; extern const char* g_b09564_4A6;
bool FileExists_4A6(RZ_4A6*);
struct Region_4A6 { char unknown_0x00[0x20]; RZD_4A6 m20; void Parse(cIGZUnknown*); void LoadCityLocations(); };
#pragma code_seg(".text$004A6B00")
void Region_4A6::LoadCityLocations()
{
    IDir_4A6* d = g_b43c94_4A6->Dirs()->Get();
    int len = d->Len();
    char* p = d->Data();
    char dummy;
    RZ_4A6 path(p, p + len, &dummy);
    AppendT_4A6(path.s, Plus_4A6(Plus_4A6(*(SStr_4A6*)&m20, '\\'), g_b09564_4A6), &dummy);
    cIGZUnknown* buf = 0;
    if (FileExists_4A6(&path)) {
        SLBuf_4A6 b(&path, 9, 0);
        cIGZUnknown* q = b.p;
        if (q) { q->AddRef(); buf = q; }
    }
    if (!buf) {
        SLBuf_4A6 b(0x856ddbac, 0x6a1eed2c, 0x2a1f0276, 9, 0);
        if (b.p) { buf = b.p; buf->AddRef(); }
    }
    if (buf) { Parse(buf); if (buf) buf->Release(); }
}
#pragma code_seg()











