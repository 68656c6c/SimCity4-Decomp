#include "cGZPersistResourceKey.h"
#include "cIGZPersistResourceManager.h"
#include "SC4MessageIDs.h"

struct cISC4Renderer_7DB6A0_007DB450 : cIGZUnknown {
    virtual void v0c_007DB450(); virtual void v10_007DB450(); virtual void v14_007DB450(); virtual void v18_007DB450();
    virtual long GetCaps(long which);
};
struct cISCPropertyHolder_7DB6A0_007DB450;
struct cISCResExemplar_7DB6A0_007DB450 : cIGZUnknown {
    virtual void v0c_007DB450(); virtual void v10_007DB450(); virtual void v14_007DB450(); virtual void v18_007DB450();
    virtual cISCPropertyHolder_7DB6A0_007DB450* AsISCPropertyHolder();
};
struct cIGZMessageTarget2_7DB6A0_007DB450;
struct cIGZMessageServer2_7DB6A0_007DB450 : cIGZUnknown {
    virtual void v0c_007DB450(); virtual void v10_007DB450();
    virtual bool AddNotification(cIGZMessageTarget2_7DB6A0_007DB450* target, unsigned long msg);
};
extern cISC4Renderer_7DB6A0_007DB450* gRenderer_7DB6A0_007DB450;
extern cIGZPersistResourceManager* gResMan_7DB6A0_007DB450;
extern cIGZMessageServer2_7DB6A0_007DB450* gMsgServer_7DB6A0_007DB450;
extern bool gNoLightmaps_7DB6A0_007DB450;

union RGBA_7DB6A0_007DB450 { unsigned v; struct { unsigned char r, g, b, a; }; };
struct PixVec_7DB6A0_007DB450 {
    RGBA_7DB6A0_007DB450 *b, *e, *c;
    PixVec_7DB6A0_007DB450() : b(0), e(0), c(0) {}
    void resize(unsigned n, const RGBA_7DB6A0_007DB450 &x);
};
struct ColorMap_7DB6A0_007DB450 {
    PixVec_7DB6A0_007DB450 data;
    unsigned w, h, pitch;
    ColorMap_7DB6A0_007DB450() {}
    static void *operator new(unsigned n) { return ::operator new(n); }
    float Min();
};
struct cIGZImage_7DB6A0_007DB450 : cIGZUnknown {
    virtual void v0c_007DB450(); virtual void v10_007DB450(); virtual void v14_007DB450(); virtual void v18_007DB450(); virtual void v1c_007DB450(); virtual void v20_007DB450();
    virtual unsigned Width(); virtual unsigned Height();
    virtual void v2c_007DB450(); virtual void v30_007DB450(); virtual void v34_007DB450(); virtual void v38_007DB450(); virtual void v3c_007DB450(); virtual void v40_007DB450(); virtual void v44_007DB450(); virtual void v48_007DB450(); virtual void v4c_007DB450(); virtual void v50_007DB450();
    virtual unsigned GetPixel(unsigned x, unsigned y);
};
struct SLBuf_7DB6A0_007DB450 {
    int a; cIGZImage_7DB6A0_007DB450 *img; char d[0x28];
    SLBuf_7DB6A0_007DB450(int a0, unsigned type, unsigned inst, int f, int g);
    ~SLBuf_7DB6A0_007DB450();
    bool Load();
};

class cSC4LightingManager_7DB6A0_007DB450 {
public:
    virtual void v00_007DB450();
    cIGZMessageTarget2_7DB6A0_007DB450* target() { return (cIGZMessageTarget2_7DB6A0_007DB450*)((char*)this + 4); }
    bool Init();
    void ReadProperties_007DB450();
    char pad_u1[4];
    bool mInitialized;
    char pad_u2[7];
    cISCPropertyHolder_7DB6A0_007DB450* mProps;
    char pad_0x14[0xc4 - 0x14];
    ColorMap_7DB6A0_007DB450* mImgA;
    ColorMap_7DB6A0_007DB450* mImgB;
    ColorMap_7DB6A0_007DB450* mImgC;
    ColorMap_7DB6A0_007DB450* mImgD;
    float mMinC;
    char pad_0xd8[0x1d4 - 0xd8];
    bool mHighQuality;
};

#pragma code_seg(".text$007DB450")
static __declspec(noinline) void CopyImageToColorMap_007DB450(cIGZImage_7DB6A0_007DB450 *img, ColorMap_7DB6A0_007DB450 *cm)
{
    unsigned w = img->Width();
    unsigned h = img->Height();
    cm->w = w;
    cm->h = h;
    cm->pitch = w;
    RGBA_7DB6A0_007DB450 fill;
    cm->data.resize(h * w, fill);
    for (unsigned y = 0; y < h; y++)
        for (unsigned x = 0; x < w; x++)
            cm->data.b[cm->pitch * y + x].v = img->GetPixel(x, y);
}
#pragma code_seg()

#pragma code_seg(".text$007DB4D0")
static __declspec(noinline) void CreateColorMap_007DB450(unsigned instance, ColorMap_7DB6A0_007DB450 **out)
{
    SLBuf_7DB6A0_007DB450 b(0, 0xa9179251, instance, 9, 0);
    if (b.Load()) {
        cIGZImage_7DB6A0_007DB450 *img = b.img;
        if (img)
            img->AddRef();
        ColorMap_7DB6A0_007DB450 *cm = new ColorMap_7DB6A0_007DB450;
        *out = cm;
        CopyImageToColorMap_007DB450(img, cm);
        if (img)
            img->Release();
    } else {
        *out = 0;
    }
}
#pragma code_seg()

#pragma code_seg(".text$007DB570")
static __declspec(noinline) void CreateBlankColorMap_007DB450(ColorMap_7DB6A0_007DB450 **out)
{
    ColorMap_7DB6A0_007DB450 *cm = new ColorMap_7DB6A0_007DB450;
    *out = cm;
    cm->w = 0x40;
    cm->h = 0x40;
    cm->pitch = 0x40;
    RGBA_7DB6A0_007DB450 c;
    cm->data.resize(0x1000, c);
    unsigned y = 0;
    c.r = 0;
    c.a = 0xff;
    for (; y < 0x40; y++) {
        unsigned x = 0;
        c.g = y > 0x20 ? 0xff : 0;
        for (; x < 0x40; x++) {
            c.b = x > 0x20 ? 0xff : 0;
            (*out)->data.b[(*out)->pitch * y + x] = c;
        }
    }
}
#pragma code_seg()


#pragma code_seg(".text$007DB6A0")
bool cSC4LightingManager_7DB6A0_007DB450::Init()
{
    if (mInitialized)
        return false;
    mHighQuality = gRenderer_7DB6A0_007DB450->GetCaps(0xc) >= 2;
    cISCResExemplar_7DB6A0_007DB450* res = 0;
    if (gResMan_7DB6A0_007DB450->GetResource(cGZPersistResourceKey(0x6534284a, 0xa9189cf0, 1), 0xa52160f5, (void**)&res, 0, 0)) {
        cISCPropertyHolder_7DB6A0_007DB450* p = res->AsISCPropertyHolder();
        cISCPropertyHolder_7DB6A0_007DB450* old = mProps;
        if (p != old) {
            if (p)
                ((cIGZUnknown*)p)->AddRef();
            mProps = p;
            if (old)
                ((cIGZUnknown*)old)->Release();
        }
    }
    ReadProperties_007DB450();
    if (gNoLightmaps_7DB6A0_007DB450) {
        CreateBlankColorMap_007DB450(&mImgA);
        CreateBlankColorMap_007DB450(&mImgB);
    } else {
        CreateColorMap_007DB450(0x917660c, &mImgA);
        CreateColorMap_007DB450(0x917660d, &mImgB);
        CreateColorMap_007DB450(0x917660e, &mImgC);
        CreateColorMap_007DB450(0x917660f, &mImgD);
        if (mImgC)
            mMinC = mImgC->Min();
    }
    cIGZMessageServer2_7DB6A0_007DB450* ms = gMsgServer_7DB6A0_007DB450;
    if (ms) {
        ms->AddNotification(target(), 0xc53d10aa);
        ms->AddNotification(target(), 0xc9f775bb);
        ms->AddNotification(target(), kSC4MessagePostAppServicesInit);
        ms->AddNotification(target(), kSC4MessageViewZRChange2);
        ms->AddNotification(target(), kSC4MessageLongTerrainOperationBegin);
        ms->AddNotification(target(), kSC4MessageLongTerrainOperationEnd);
        ms->AddNotification(target(), kSC4MessageTerrainHeightsChanged);
    }
    mInitialized = true;
    if (res)
        res->Release();
    return true;
}
#pragma code_seg()
