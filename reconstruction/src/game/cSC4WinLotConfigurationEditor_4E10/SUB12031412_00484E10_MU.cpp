#include "cS3DVector3.h"
#pragma code_seg(".text$00484E10")
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16

struct V2_4E10_00484E10 {
    float x, z;
    __forceinline V2_4E10_00484E10(float a, float b) : x(a), z(b) {}
    __forceinline V2_4E10_00484E10& operator+=(const V2_4E10_00484E10& v) { x += v.x; z += v.z; return *this; }
};
struct Rect_4E10_00484E10 {
    V2_4E10_00484E10 mn, mx;
};
struct LCO_4E10_00484E10 {
    unsigned char type;
    char unknown_0x01[3];
    cS3DVector3 pos;
    Rect_4E10_00484E10 r;
    int f20;
    unsigned id;
    void* buf;
    void* bufe;
    void* bufc;
    LCO_4E10_00484E10(const LCO_4E10_00484E10&);
    __forceinline void Offset(float dx, float dz)
    {
        pos += cS3DVector3(dx, 0.0f, dz);
        V2_4E10_00484E10 d(dx, dz);
        r.mx += d;
        r.mn += d;
    }
};
struct LCOVec_4E10_00484E10 {
    LCO_4E10_00484E10* b; LCO_4E10_00484E10* e; LCO_4E10_00484E10* c;
    LCO_4E10_00484E10* insert(LCO_4E10_00484E10* where, const LCO_4E10_00484E10& v);
    __forceinline LCO_4E10_00484E10* begin() { return b; }
};
struct Doc_4E10_00484E10 { char unknown_0x00[0x90]; LCOVec_4E10_00484E10 objs; };
struct cIGZCOM_4E10_00484E10 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool vf7(unsigned*); };
cIGZCOM_4E10_00484E10* GZCOM_4E10_00484E10();
void RZSTLFree(void *block);

struct cSC4WinLotConfigurationEditor_4E10_00484E10 {
    V64 V16 V4 V4 V4
    virtual void vf92_00484E10();
    bool Test(LCO_4E10_00484E10*);
    void SetSelectedLotConfigurationObject_00484E10(LCO_4E10_00484E10*);
    void SetTitle_00484E10();
    void TriggerLotConfigurationRedraw_00484E10();
    void Add(const LCO_4E10_00484E10& src, int, int);
    char unknown_0x04[0x128]; char field_0x12c; char unknown_0x12d[0x63]; Doc_4E10_00484E10 *field_0x190;
};

void cSC4WinLotConfigurationEditor_4E10_00484E10::Add(const LCO_4E10_00484E10& src, int, int)
{
    if (src.type <= 2 || src.type == 4) {
        LCO_4E10_00484E10 o(src);
        unsigned id;
        GZCOM_4E10_00484E10()->vf7(&id);
        o.id = id;
        o.Offset(4.0f, 4.0f);
        if (!Test(&o))
            o.Offset(-8.0f, -8.0f);
        if (!Test(&o))
            o.Offset(4.0f, 0.0f);
        if (!Test(&o))
            o.Offset(-8.0f, 8.0f);
        field_0x190->objs.insert(field_0x190->objs.begin(), o);
        SetSelectedLotConfigurationObject_00484E10(field_0x190->objs.begin());
        field_0x12c = 1;
        SetTitle_00484E10();
        TriggerLotConfigurationRedraw_00484E10();
        vf92_00484E10();
        if (o.buf)
            RZSTLFree(o.buf);
    }
}
#pragma code_seg()
