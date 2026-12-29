// 00743A10: named unsigned w, h read together at the top (fild straight from the member)
//@@block 00743A10
#include <math.h>
#pragma intrinsic(sin, cos)
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
struct T1Grid_00743A10 { int p0, p4; unsigned int w; unsigned long h; int p10, p14, p18; unsigned char **data; };
struct T1Src_00743A10 { V1 V1 V1 virtual T1Grid_00743A10 *GetGrid(); };
struct T1Map_00743A10 { int p0, p4; T1Src_00743A10 *src; unsigned char flag; char pad_u1[3]; float *heights; };
struct T1Cfg_00743A10 { char p0[0x1c]; float scale; };
struct T1Ang_00743A10 { char p0[0x68]; float a68; float a6c; };
struct T1Probe_00743A10 { float x, y; int p8, pc; int idx; unsigned char result; char pad_0x15[3]; int p18, p1c; T1Map_00743A10 *map; T1Cfg_00743A10 *cfg; T1Ang_00743A10 *ang; };
extern float DAT_00b0d688_00743A10;
extern const float DAT_00ab3b5c_00743A10;
#pragma code_seg(".text$00743A10")
bool __stdcall T1Sample_00743A10(int px, int py, T1Probe_00743A10 *p)
{
    T1Grid_00743A10 *g = p->map->src->GetGrid();
    float f = p->map->heights[p->idx] * p->cfg->scale;
    float ang;
    if (p->map->flag)
        ang = p->ang->a6c;
    else
        ang = p->ang->a68;
    unsigned int w = g->w, h = g->h;
    float fw = (float)g->w;
    float sc = DAT_00ab3b5c_00743A10 / (f / fw);
    float dx = (px - (int)(DAT_00b0d688_00743A10 * p->x)) * sc;
    float dy = (py - (int)(DAT_00b0d688_00743A10 * p->y)) * sc;
    float c = (float)cos(ang);
    float s = (float)sin(ang);
    unsigned int u = (int)(c * dx + s * dy + fw * 0.5f);
    unsigned int v = (int)(c * dy - s * dx + (float)h * 0.5f);
    if (u < w && v < h) {
        p->result = (*g->data)[v * w + u];
        return true;
    }
    return false;
}
#pragma code_seg()








