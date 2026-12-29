//@@block 004A45A0
#include <vector>
#include <algorithm>
struct Pt_4A4_004A45A0 { long x, y, z; };
struct Rect_4A4_004A45A0 { int x0, y0, x1, y1; };
struct Region_4A4_004A45A0 {
    char p[0x44]; std::vector<Pt_4A4_004A45A0> pts;
    void GetBoundingRect(Rect_4A4_004A45A0 *r);
};
#pragma code_seg(".text$004A45A0")
void Region_4A4_004A45A0::GetBoundingRect(Rect_4A4_004A45A0 *r)
{
    std::vector<Pt_4A4_004A45A0>::iterator p = pts.begin();
    std::vector<Pt_4A4_004A45A0>::iterator e = pts.end();
    r->y0 = 0x7fffffff;
    r->x0 = 0x7fffffff;
    r->x1 = (int)0x80000000;
    r->y1 = (int)0x80000000;
    for (; p != e; ++p)
    {
        r->x0 = std::min(r->x0, (int)p->x);
        r->y0 = std::min(r->y0, (int)p->y);
        r->x1 = std::max(r->x1, (int)p->x);
        r->y1 = std::max(r->y1, (int)p->y);
    }
    if (r->x1 - r->x0 <= 0 || r->y1 - r->y0 <= 0)
    {
        r->x0 = 0;
        r->y0 = 0;
        r->x1 = 0;
        r->y1 = 0;
    }
}
#pragma code_seg()



