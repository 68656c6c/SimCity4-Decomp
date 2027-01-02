#ifndef VP
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#endif
extern "C" double __stdcall sin(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sin, sqrt)
template <class T> struct W_prmw_004ED3F0 { T v; W_prmw_004ED3F0() {} W_prmw_004ED3F0(T x) : v(x) {} operator T &() { return v; } operator const T &() const { return v; } W_prmw_004ED3F0 &operator=(T x) { v = x; return *this; } };
struct G995g_V3_004ED3F0 { float x, y, z; };
struct G995g_Props_004ED3F0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual bool Set(unsigned long id, unsigned long v, unsigned char f); virtual unsigned long Get(unsigned long id); };
struct G995g_View_004ED3F0 { void ProjectPointToViewportCoordinates2D(G995g_V3_004ED3F0* p); char unknown_0x00[0x28]; W_prmw_004ED3F0<int> w; W_prmw_004ED3F0<int> h; };
extern G995g_View_004ED3F0* g995g_view_004ED3F0;
struct G995g_Input_004ED3F0 { unsigned long GetCursor(); };
template<class T> __forceinline const T& G995g_min_004ED3F0(const T& a, const T& b) { return b < a ? b : a; }
template<class T> __forceinline const T& G995g_max_004ED3F0(const T& a, const T& b) { return a < b ? b : a; }
struct G995g_X_004ED3F0 { char pad_0x0[0x24]; G995g_Input_004ED3F0* f_0x24;  bool UpdateVolPan(G995g_Props_004ED3F0* src, G995g_Props_004ED3F0* dst); };
template <class T> inline T *W_addr_004ED3F0(T &r) { return &r; }
#pragma code_seg(".text$004ED3F0")
bool G995g_X_004ED3F0::UpdateVolPan(G995g_Props_004ED3F0* src, G995g_Props_004ED3F0* dst)
{
    dst->Set(0x20, src->Get(0x20), 1);
    dst->Set(0x21, src->Get(0x21), 1);
    dst->Set(0x22, src->Get(0x22), 1);
    dst->Set(0x40, src->Get(0x40), 1);
    dst->Set(0x41, src->Get(0x41), 1);
    dst->Set(0x42, src->Get(0x42), 1);
    float scale = (float)src->Get(0x38) * 0.01f;
    G995g_V3_004ED3F0 pos;
    pos.x = (float)(int)src->Get(0x20);
    pos.y = (float)(int)src->Get(0x21);
    pos.z = (float)(int)src->Get(0x22);
    if (g995g_view_004ED3F0 == 0)
    {
        return false;
    }
    g995g_view_004ED3F0->ProjectPointToViewportCoordinates2D(&pos);
    int sx = (int)pos.x;
    int w = g995g_view_004ED3F0->w;
    int h = g995g_view_004ED3F0->h;
    int dx = sx - w / 2;
    int dy = (int)pos.y - h / 2;
    float dist = (float)sqrt((double)(dy * dy + dx * dx));
    float half = (float)(h + w) * 0.5f;
    half = half * scale;
    float r;
    r = 1024.0f;
    if (dist > half)
    {
        r = 1024.0f / (dist / half);
    }
    int vol = (int)r;
    float fs_12 = (float)sx * 3.14159265f;
    float ang = fs_12 * 0.0009765625f;
    float pan = 512.0f * (float)sin(ang);
    if (ang > 1.5707964f)
    {
        pan = 1024.0f - pan;
    }
    long ip = (int)pan;
    ip = G995g_min_004ED3F0(ip, 1024L);
    ip = G995g_max_004ED3F0(ip, 0L);
    dst->Set(0x16, ip, 1);
    int a15 = (int)src->Get(0x15);
    int v = a15 * (int)src->Get(0x14) / 1024 * vol / 1024;
    unsigned long cur = f_0x24 ? f_0x24->GetCursor() : 0;
    unsigned long fv = cur * v / 1024;
    src->Set(0xc, fv, 1);
    return dst->Set(0x15, fv, 0);
}
#pragma code_seg()
