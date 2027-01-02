#include "cS3DVector3.h"
struct Box { cS3DVector3 lo; cS3DVector3 hi; };
struct cBoxSrc {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetBox(Box *b); };
struct cInst { char unknown_0x00[0x18]; cBoxSrc *f18; };
struct cView { bool IsBoundingBoxInViewFrustum(const cS3DVector3 &a, const cS3DVector3 &b); bool IsBoundingBoxInDrawFrustum(const cS3DVector3 &a, const cS3DVector3 &b); };
struct cRenderer {
    char unknown_0x00[0x114]; cView *f114;
    bool IsModelVisible(cInst *a, int mode);
};
#pragma code_seg(".text$007C5260")
bool cRenderer::IsModelVisible(cInst *a, int mode)
{
    Box b;
    b.lo.x = 1.0f; b.lo.y = 1.0f; b.lo.z = 1.0f;
    b.hi.x = 0.0f; b.hi.y = 0.0f; b.hi.z = 0.0f;
    a->f18->GetBox(&b);
    if (mode == 2)
        return f114->IsBoundingBoxInViewFrustum(b.lo, b.hi);
    return f114->IsBoundingBoxInDrawFrustum(b.lo, b.hi);
}
#pragma code_seg()




