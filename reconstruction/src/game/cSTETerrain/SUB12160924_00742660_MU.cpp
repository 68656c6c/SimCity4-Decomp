#include "cSTETerrain.h"
struct View2660_00742660 { void GetVisibleEdges(int* first, int* second); };   // 0x7F7750
extern View2660_00742660* g_b43dd8_00742660;
extern float g_b0d5dc_00742660;
struct E8_2660_00742660 { char pad_0x0[0x64]; float lo, hi; };
inline const float& Min2660_00742660(const float& a, const float& b) { return b < a ? b : a; }
inline const float& Max2660_00742660(const float& a, const float& b) { return a < b ? b : a; }
#pragma code_seg(".text$00742660")
void cSTETerrain::ComputeMinAndMaxAltitudeForTerrainRedisplay(const SC4Rect<int32_t> &area, float &mn, float &mx)
{
    bool b1 = false;
    bool b2 = false;
    if (area.left != bounds.left || area.top != bounds.top || area.right != bounds.right || area.bottom != bounds.bottom)
        FindMinAndMaxHeights(area, mn, mx);
    else
    {
        mn = minHeight;
        mx = maxHeight;
    }
    if (g_b43dd8_00742660)
    {
        bool e[4];
        e[0] = false; e[1] = false; e[2] = false; e[3] = false;
        if (area.top <= 0) e[0] = true;
        if (static_cast<uint32_t>(area.right) >= cellCountX) e[1] = true;
        if (static_cast<uint32_t>(area.bottom) >= cellCountZ) e[2] = true;
        if (area.left <= 0) e[3] = true;
        int edge[2];
        g_b43dd8_00742660->GetVisibleEdges(&edge[0], &edge[1]);
        if (e[edge[0]] || e[edge[1]])
        {
            mn = 0.0f;
            b1 = true;
        }
    }
    float lo = 3.4028235e38f;
    float hi = -3.4028235e38f;
    if (view)
    {
        lo = reinterpret_cast<E8_2660_00742660 *>(view)->lo;
        hi = reinterpret_cast<E8_2660_00742660 *>(view)->hi;
    }
    if (lo > maxHeight)
    {
        mx = lo;
        b2 = true;
    }
    if (!b1)
    {
        if (hi < minHeight)
            mn = hi;
        else
        {
            float v = mn -= 20.0f;
            hi = Min2660_00742660(minHeight, hi);
            if (v < hi)
                mn = hi;
        }
    }
    if (!b2)
    {
        float v = mx + 20.0f;
        mx = v;
        float m = Max2660_00742660(maxHeight, lo);
        if (m < v)
            mx = m;
    }
    if (mn < 0.0f)
        mn = 0.0f;
    if (mx > g_b0d5dc_00742660)
        mx = g_b0d5dc_00742660;
    if (mx < seaLevel)
        mx = seaLevel;
}
#pragma code_seg()
