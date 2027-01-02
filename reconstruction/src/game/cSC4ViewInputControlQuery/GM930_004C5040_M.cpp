#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct Rc818 { int l, t, r, b; };
struct Img818 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20();
    virtual int H(); virtual unsigned W(); };
struct Gfx818 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual char Begin(int); virtual void End(int);
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void Clip(Rc818*); };
struct Own818 { V16 V16 V16 V16 V16 V4 V4 V4 V1 V1 virtual Gfx818* Gfx(); };
struct Ctl818 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual Own818* Own(); virtual void vfn_0x10(); virtual void Img(int, Img818**); };
void FUN_008d8bc0(Gfx818*, Img818*, Rc818*, Rc818*, int, int, int);
#pragma code_seg(".text$004C5040")
void DrawPerformanceMeter(Ctl818* ctl, float frac)
{
    Gfx818* g = ctl->Own()->Gfx();
    Img818* img = 0;
    ctl->Img(0x20732180, &img);
    if (g->Begin(0x8010))
    {
        if (img)
        {
            Rc818 rect;
            g->Clip(&rect);
            Rc818 src;
            Img818* i1 = img;
            Img818* i2 = img;
            int bot = (img->W() >> 1) - rect.t + rect.b;
            int hh = i1->H();
            src.t = i2->W() >> 1;
            src.l = 0;
            src.r = hh;
            src.b = bot;
            FUN_008d8bc0(g, img, &src, &rect, 0, 0, 0);
            int l = rect.l;
            rect.r = l + (int)((rect.r - l) * frac);
            int d = rect.b - rect.t;
            src.r = img->H();
            src.l = 0;
            src.t = 0;
            src.b = d;
            FUN_008d8bc0(g, img, &src, &rect, 0, 0, 0);
        }
        g->End(0x8010);
    }
    if (img)
        img->Release();
}
#pragma code_seg()





