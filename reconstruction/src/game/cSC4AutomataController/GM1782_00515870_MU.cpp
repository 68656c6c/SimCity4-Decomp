#include "cS3DVector3.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
#define V64 V16 V16 V16 V16
struct View854_00515870 { bool InFrustum(cS3DVector3*); };
struct Terr854_00515870 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28(); virtual void vfn_0x2c();
    virtual void vfn_0x30();
    virtual float Alt(float x, float z); };
struct City854_00515870 { V64 V16 V16 V1 V1 virtual bool InBounds(float x, float z); };
extern View854_00515870* g_b43dd8_00515870;
extern Terr854_00515870* g_b43cf4_00515870;
extern City854_00515870* g_b43cec_00515870;
extern float g_b227cc_00515870;
struct AC854_00515870 {
  virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
  virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
  virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
  virtual void GetPos_00515870(cS3DVector3*);
  virtual bool Flag(int);
  virtual void SetFlag(int, bool);
  virtual void vfn_0x38(); virtual void vfn_0x3c(); virtual void vfn_0x40(); virtual void vfn_0x44();
  virtual void vfn_0x48(); virtual void vfn_0x4c(); virtual void vfn_0x50();
  virtual void GetBox_00515870(cS3DVector3*, cS3DVector3*);
  bool HandleViewChanged();
};
#pragma code_seg(".text$00515870")
bool AC854_00515870::HandleViewChanged()
{
    View854_00515870* view = g_b43dd8_00515870;
    if (!view || !g_b43cf4_00515870)
        return true;
    bool inView = false;
    if (Flag(0x200))
        inView = true;
    else
    {
        cS3DVector3 A, B;
        GetBox_00515870(&A, &B);
        {
            cS3DVector3 pos(g_b227cc_00515870, g_b227cc_00515870, g_b227cc_00515870);
            GetPos_00515870(&pos);
            City854_00515870* city = g_b43cec_00515870;
            if (city->InBounds(A.x, A.z))
                A.y = g_b43cf4_00515870->Alt(A.x, A.z);
            else
                A.y = pos.y;
            if (city->InBounds(B.x, B.z))
                B.y = g_b43cf4_00515870->Alt(B.x, B.z);
            else
                B.y = pos.y;
        }
        cS3DVector3 c(g_b227cc_00515870, g_b227cc_00515870, g_b227cc_00515870);
        GetPos_00515870(&c);
        if (view->InFrustum(&c))
            inView = true;
        else
        {
            c = A;
            if (view->InFrustum(&c))
                inView = true;
            else
            {
                c.x = B.x;
                if (view->InFrustum(&c))
                    inView = true;
                else
                {
                    c = B;
                    if (view->InFrustum(&c))
                        inView = true;
                    else
                    {
                        c.x = A.x;
                        if (view->InFrustum(&c))
                            inView = true;
                    }
                }
            }
        }
    }
    SetFlag(4, inView);
    return true;
}
#pragma code_seg()
