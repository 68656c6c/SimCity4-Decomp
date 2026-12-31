// @place 007AC620 ?SetMouseScroll@cSC4WinRegionScroll_007AC620@@QAEXHH@Z
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct RsRect_007AC620 { int l, t, r, b; };
struct RsImg_007AC620 {
    virtual void vfn_0x00(); virtual void AddRef();
        virtual void vfn_0x08(); virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14();
        virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24();
        virtual void vfn_0x28(); virtual void vfn_0x2c();
        virtual RsRect_007AC620 *GetRect();
        virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40();
        virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
        virtual void vfn_0x54(); virtual void vfn_0x58();
        virtual void SetColor(int);
    virtual void vfn_0x60(); virtual void vfn_0x64(); virtual void vfn_0x68(); virtual void vfn_0x6c();
    virtual void vfn_0x70(); virtual void vfn_0x74();
    virtual int MakeColor(int, int, int);
};
struct RsImgLoader_007AC620 {
    int a; RsImg_007AC620 *img; char unknown_0x08[0x28];
    RsImgLoader_007AC620(unsigned, unsigned, unsigned, int, int);
    ~RsImgLoader_007AC620();
};
struct RsWin_007AC620 {
    V16 V16 V16 V4 V1 V1 V1 virtual void SetArea(int, int, int, int);
    V4 V4 V4 virtual void SetFlag(unsigned, int); virtual void Done();
};
struct RsObj_007AC620 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void Release(); virtual RsWin_007AC620 *GetWin(); };
struct RsWM_007AC620 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38();
    virtual RsObj_007AC620 *Create(unsigned, RsImg_007AC620 *, int); };
RsWM_007AC620 *GetRsWM_007AC620();
struct RsParent_007AC620 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34(); virtual void vfn_0x38(); virtual void vfn_0x3c();
    virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c();
    virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void Add(RsWin_007AC620 *); };
struct cSC4WinRegionScroll_007AC620 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14();
    virtual RsParent_007AC620 *GetWindowManager_007AC620();
        virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
        virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
        virtual bool ChildAdd_007AC620(RsWin_007AC620 *);
    virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44(); virtual void vfn_0x48();
    virtual void vfn_0x4c(); virtual void vfn_0x50(); virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual void vfn_0x5c(); virtual void vfn_0x60(); virtual void vfn_0x64();
    virtual void ChildToFront(RsWin_007AC620 *);
    char unknown_0x04[0xd8];
    int mx;
    int my;
    char unknown_0xe4[0x25];
    char active;
    char unknown_0x10a[2];
    RsImg_007AC620 *img;
    void SetMouseScroll(int x, int y);
};

void cSC4WinRegionScroll_007AC620::SetMouseScroll(int x, int y)
{
    mx = x;
    my = y;
    active = 1;
    if (img == 0) {
        RsImgLoader_007AC620 ld(0x856ddbac, 0x46a006b0, 0x94ac89a, 1, 0);
        img = ld.img;
        if (img) {
            img->AddRef();
            img->SetColor(img->MakeColor(0xff, 0, 0xff));
        }
    }
    if (img) {
        RsRect_007AC620 rc = *img->GetRect();
        int dy = -((rc.b - rc.t) / 2);
        int dx = -((rc.r - rc.l) / 2);
        rc.l += dx; rc.r += dx;
        rc.t += dy; rc.b += dy;
        int y0 = my, x0 = mx;
        rc.l += x0; rc.r += x0;
        rc.t += y0; rc.b += y0;
        RsObj_007AC620 *o = GetRsWM_007AC620()->Create(0x48e945b4, img, 1);
        if (o) {
            RsWin_007AC620 *w = o->GetWin();
            w->SetArea(rc.l, rc.t, rc.r, rc.b);
            w->SetFlag(2, 0);
            w->SetFlag(0x200000, 1);
            w->SetFlag(4, 1);
            w->Done();
            if (!ChildAdd_007AC620(w))
                GetWindowManager_007AC620()->Add(w);
            else
                ChildToFront(w);
            o->Release();
        }
    }
}
