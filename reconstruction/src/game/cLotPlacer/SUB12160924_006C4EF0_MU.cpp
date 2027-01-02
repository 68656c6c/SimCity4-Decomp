// cSC4LotDeveloper::GetPositionForLotConfigurationObject (class tables): world position
// and orientation of a lot configuration object inside a lot.
#include "cS3DVector3.h"
#include "gzcom.h"
#include "SC4Rect.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct Pt2_006C4EF0 { float x, z; };
struct Desc_006C4EF0 { unsigned char type; unsigned char b1; unsigned char b2; unsigned char b3; cS3DVector3 size; float o[4]; };
struct IObj_006C4EF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual int Flags(); virtual void vfn_0x34(); virtual void GetRect(SC4Rect<int32_t>*); virtual void vfn_0x3c(); virtual float GetY();
    virtual void vfn_0x44(); virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
    virtual void vfn_0x54(); virtual void vfn_0x58();
    virtual int Orient(); };
struct IGrid_006C4EF0 { V64 V16 V16 virtual void CellToWorld(int, int, float*, float*); };
struct IA1_006C4EF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual bool Get(); };
struct IHt_006C4EF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual float Height(float, float); };
struct IQ_006C4EF0 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPos(cS3DVector3*); };
struct IP_006C4EF0 { virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual IQ_006C4EF0* Get(); };
struct cLotPlacer_006C4EF0 {
    V16 virtual float Calc_006C4EF0(float*, int, bool); V16 V16 V1 V1 virtual IP_006C4EF0* Find(IObj_006C4EF0*);
    char pad[0x18]; IGrid_006C4EF0* m1c; char pad2[0x1c]; IHt_006C4EF0* m3c;
    void GetPositionForLotConfigurationObject(IObj_006C4EF0*, IA1_006C4EF0*, Desc_006C4EF0*, cS3DVector3*, int*);
};
#pragma code_seg(".text$006C4EF0")
void cLotPlacer_006C4EF0::GetPositionForLotConfigurationObject(IObj_006C4EF0* o, IA1_006C4EF0* a1, Desc_006C4EF0* s, cS3DVector3* out, int* orOut)
{
    SC4Rect<int32_t> r;
    float rc[4];
    float x0, z0, x1, z1;
    o->GetRect(&r);
    m1c->CellToWorld(r.left, r.top, &x0, &z0);
    m1c->CellToWorld(r.right + 1, r.bottom + 1, &x1, &z1);
    int orient = o->Orient();
    float w = s->size.x;
    cS3DVector3 dims;   // x is never used: the width is read straight from s
    dims.y = s->size.y;
    dims.z = s->size.z;
    if (s->type == 2)
    {
        w = ((float)(int)(w * 0.0625f) + 0.5f) * 16.0f;
        dims.z = ((float)(int)(dims.z * 0.0625f) + 0.5f) * 16.0f;
    }
    Pt2_006C4EF0 corners[2];   // [0] far corner, [1] near corner
    switch (orient)
    {
    case 0:
        out->x = x1 - w;
        out->z = z1 - dims.z;
        corners[1].x = x1 - s->o[0];
        corners[1].z = z1 - s->o[1];
        corners[0].x = x1 - s->o[2];
        corners[0].z = z1 - s->o[3];
        break;
    case 1:
        out->x = dims.z + x0;
        out->z = z1 - w;
        corners[1].x = x0 + s->o[3];
        corners[1].z = z1 - s->o[0];
        corners[0].x = x0 + s->o[1];
        corners[0].z = z1 - s->o[2];
        break;
    case 2:
        out->x = w + x0;
        out->z = dims.z + z0;
        corners[1].x = x0 + s->o[2];
        corners[1].z = z0 + s->o[3];
        corners[0].x = x0 + s->o[0];
        corners[0].z = z0 + s->o[1];
        break;
    case 3:
        out->x = x1 - dims.z;
        out->z = w + z0;
        corners[1].x = x1 - s->o[1];
        corners[1].z = z0 + s->o[2];
        corners[0].x = x1 - s->o[3];
        corners[0].z = z0 + s->o[0];
        break;
    default:
        out->x = 0.0f;
        out->z = 0.0f;
        corners[1].x = 0.0f;
        corners[1].z = 1.0f;
        corners[0].x = 0.0f;
        corners[0].z = 1.0f;
        break;
    }
    if (o->Flags() & 1)
    {
        out->y = o->GetY();
    }
    else
    {
        IP_006C4EF0* p = Find(o);
        if (p)
        {
            cS3DVector3 pos;
            p->Get()->GetPos(&pos);
            out->y = pos.y;
        }
        else
        {
            bool f = a1 ? a1->Get() : false;
            unsigned char t = s->type;
            if (t > 0 && (t <= 2 || t == 4))
            {
                out->y = m3c->Height(out->x, out->z);
            }
            else
            {
                rc[0] = corners[1].x;
                rc[1] = corners[1].z;
                rc[2] = corners[0].x;
                rc[3] = corners[0].z;
                out->y = Calc_006C4EF0(rc, 0, f);
            }
        }
    }
    out->y = dims.y + out->y;
    *orOut = orient;
    *orOut = (orient + s->b2) % 4;
}
#pragma code_seg()
