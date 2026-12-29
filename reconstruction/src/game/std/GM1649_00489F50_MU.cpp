//@@block 00489F50
// mac: cSC4WinLotConfigurationEditor::DoSetLotSizeUI helper (00489F50)
#include <vector>
struct Bounds_489F50_00489F50 { int pad; float w; int pad2; float h; };
struct Mgr_489F50_00489F50 {
    virtual void v0_00489F50(); virtual void v1_00489F50(); virtual void v2_00489F50(); virtual void v3();
    virtual void v4(); virtual void v5_00489F50(); virtual void v6_00489F50(); virtual void v7_00489F50(); virtual void v8_00489F50();
    virtual int GetIDs(std::vector<unsigned long> &, unsigned long);
    virtual void v10_00489F50(); virtual void v11_00489F50(); virtual void v12_00489F50(); virtual void v13_00489F50();
    virtual Bounds_489F50_00489F50 *GetBounds(unsigned long);
};
struct Size_489F50_00489F50 { float w, h, a, b; };
extern Mgr_489F50_00489F50 *DAT_00b43d10_00489F50;
#pragma code_seg(".text$00489F50")
void __stdcall GetMaxFootprintForPropFamilies_00489F50(const std::vector<unsigned long> &ids, Size_489F50_00489F50 &out)
{
    Mgr_489F50_00489F50 *m = DAT_00b43d10_00489F50;
    out.a = 0;
    out.b = 0;
    out.w = 2.0f;
    out.h = 2.0f;
    int i = 0;
    int n = ids.size();
    for (; i < n; i++)
    {
        unsigned long id = ids[i];
        Bounds_489F50_00489F50 *b = m->GetBounds(id);
        if (b)
        {
            if (out.w < b->w)
            {
                out.w = b->w;
            }
            if (out.h < b->h)
            {
                out.h = b->h;
            }
        }
        else
        {
            std::vector<unsigned long> v;
            if (m->GetIDs(v, id))
            {
                std::vector<unsigned long>::iterator e = v.end();
                for (std::vector<unsigned long>::iterator it = v.begin(); it != e; ++it)
                {
                    unsigned a_1 = *it;
                    Bounds_489F50_00489F50 *c = m->GetBounds(a_1);
                    if (c)
                    {
                        if (out.w < c->w)
                        {
                            out.w = c->w;
                        }
                        if (out.h < c->h)
                        {
                            out.h = c->h;
                        }
                    }
                }
            }
        }
    }
}
#pragma code_seg()


