typedef unsigned char TD_006F8970; typedef unsigned char TS_006F8970;
struct Row6B_006F8970_006F8970 { char* p; int a; int b; };
struct Grid6B_006F8970_006F8970 { Row6B_006F8970_006F8970* rows; };
struct Img6B_006F8970_006F8970 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual int s11(); virtual int s12(); virtual int s13();
    virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
    virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54();
    virtual void vfn_0x58(); virtual void vfn_0x5c();
    virtual Grid6B_006F8970_006F8970* s24(); virtual Grid6B_006F8970_006F8970* s25(); };
typedef void (*CB6B_006F8970)(TD_006F8970*, TS_006F8970, int);
#pragma code_seg(".text$006F8970")
void ProcessTwoGridsWithCallback(Img6B_006F8970_006F8970* a, Img6B_006F8970_006F8970* b, CB6B_006F8970 cb_006F8970_006F8970, int ctx)
{
    int sa = a->s11();
    int h = a->s12();
    int w = a->s13();
    Grid6B_006F8970_006F8970* dst = a->s24();
    int sb = b->s11();
    int hb = b->s12();
    int wb = b->s13();
    Grid6B_006F8970_006F8970* src = b->s25();
    int y;
    int x;
    if (sa == sb)
    {
        for (y = 0; y < h; y++)
        {
            for (x = 0; x < w; x++)
            {
                cb_006F8970_006F8970((TD_006F8970*)dst->rows[y].p + x, ((TS_006F8970*)src->rows[y].p)[x], ctx);
            }
        }
        return;
    }
    if (sa > sb)
    {
        int y_s1;
        int s = sa - sb;
        for (y_s1 = 0; y_s1 < h; y_s1++)
        {
            for (x = 0; x < w; x++)
            {
                int y1 = (y_s1 + 1) << s;
                int y0 = y_s1 << s;
                int x0 = x << s;
                int x1 = (x + 1) << s;
                int sum = 0;
                for (int yy = y0; yy < y1; yy++)
                {
                    for (int xx = x0; xx < x1; xx++)
                    {
                        sum += ((TS_006F8970*)src->rows[yy].p)[xx];
                    }
                }
                sum >>= s;
                sum >>= s;
                cb_006F8970_006F8970((TD_006F8970*)dst->rows[y_s1].p + x, sum, ctx);
            }
        }
        return;
    }
    {
        int y_s1;
        int x_s1;
        int s = sb - sa;
        for (y_s1 = 0; y_s1 < hb; y_s1++)
        {
            for (x_s1 = 0; x_s1 < wb; x_s1++)
            {
                int v = ((TS_006F8970*)src->rows[y_s1].p)[x_s1];
                int y1 = (y_s1 + 1) << s;
                int y0 = y_s1 << s;
                int x0 = x_s1 << s;
                int x1 = (x_s1 + 1) << s;
                for (int yy = y0; yy < y1; yy++)
                {
                    for (int xx = x0; xx < x1; xx++)
                    {
                        cb_006F8970_006F8970((TD_006F8970*)dst->rows[yy].p + xx, v, ctx);
                    }
                }
            }
        }
    }
}
#pragma code_seg()










