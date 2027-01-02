#include <vector>
#include "cISTEOverlayManager.h"
#include "cISTETerrainView.h"
#include "cS3DVector2.h"
#include "cS3DVector3.h"

inline int RoundDown_00582090(float value)
{
    float biased = (value - 0.5f) + 12582912.0f;
    int index = *reinterpret_cast<int *>(&biased) - 0x4b400000;
    if (value == (float)(index + 1))
    {
        index = index + 1;
    }
    return index;
}
// codegen-only: both SampleCurve are __forceinline, the original expands them at every use (plain inline: rel 0.359 or more)
__forceinline float SampleCurve_00582090(const std::vector<float> &curve, float t)
{
    unsigned int last = curve.size() - 1;
    if (last == 0)
    {
        return curve[0];
    }
    float position = (float)last * t;
    int index = RoundDown_00582090(position);
    float fraction = position - (float)(unsigned int)index;
    if (fraction > 0.0f)
    {
        return (curve[index + 1] - curve[index]) * fraction + curve[index];
    }
    return curve[index];
}
__forceinline cS3DVector3 SampleCurve_00582090(const std::vector<cS3DVector3> &curve, float t)
{
    unsigned int last = curve.size() - 1;
    if (last == 0)
    {
        return curve[0];
    }
    float position = (float)last * t;
    int index = RoundDown_00582090(position);
    float fraction = position - (float)(unsigned int)index;
    if (fraction > 0.0f)
    {
        cS3DVector3 next = curve[index + 1] * fraction;
        return curve[index] * (1.0f - fraction) + next;
    }
    return curve[index];
}
namespace SL { cISTETerrainView *TerrainView(); }   // 0x00602160
struct cDecalManagerRef_00582090
{
    cISTEOverlayManager *p;
    cDecalManagerRef_00582090 &operator=(cISTEOverlayManager *manager);        // 005447B0
    cISTEOverlayManager *operator->() const { return p; }
};
struct DecalDescription_00582090
{
    unsigned int flags;                  // +0x0
    int texture;                         // +0x4
    unsigned char drawMode;              // +0x8
    unsigned char repeatMode;            // +0x9, 2: one shot, 3: hold the last value
    int field_0xc;
    std::vector<float> rotationCurve;    // +0x10
    std::vector<float> scaleCurve;       // +0x1c
    std::vector<float> opacityCurve;     // +0x28
    std::vector<cS3DVector3> colorCurve;        // +0x34
    std::vector<float> aspectCurve;      // +0x40
    char pad_0x4c[0xc];
    float field_0x58;
    float offsetU, offsetV;
    bool Flag(int bit) const { return (flags >> bit) & 1; }
};
class cSC4DecalEffect_00582090
{
public:
    virtual void Start(int transition);
    char pad_0x4[4];
    bool started;                   // +0x8
    DecalDescription_00582090 description;   // +0xc
    uint32_t decal;                  // +0x70
    char pad_0x74[0x70];
    cS3DVector2 position;                    // +0xe4
    float scale;                    // +0xec
    float rotation;                 // +0xf0
    float opacity;                  // +0xf4
    float scaleFactor;              // +0xf8
    float rotationFactor;           // +0xfc
    float field_0x100;
    float aspectFactor;             // +0x104
    float opacityFactor;            // +0x108
    float field_0x10c;
    bool screenSpace;               // +0x110
    float time;                     // +0x114
    float rate;                     // +0x118
    cS3DTextureBinding *textureObject;   // +0x11c, reference-counted, released in 0x00583480
    cDecalManagerRef_00582090 decalManager;  // +0x120
};
#pragma code_seg(".text$00582090")
// Creates the decal in the manager its flags select and sets it up with the curves at the start (or, held, at the end).
void cSC4DecalEffect_00582090::Start(int transition)
{
    if (!started)
    {
        float t = 0.0f;
        if (transition != 0)
        {
            if (description.repeatMode == 2)
            {
                return;
            }
            if (description.repeatMode == 3)
            {
                t = 1.0f;
            }
        }
        cISTETerrainView *view = SL::TerrainView();
        if (!view)
        {
            return;
        }
        if (!decalManager.p)
        {
            int kind;
            if (description.Flag(6))
            {
                if (description.Flag(2))
                {
                    kind = 1;
                }
                else
                {
                    kind = 0;
                }
            }
            else
            {
                if (description.Flag(2))
                {
                    kind = 3;
                }
                else
                {
                    kind = 2;
                }
            }
            decalManager = view->GetOverlayManager(kind);
            if (!decalManager.p)
            {
                return;
            }
        }
        float decalScale = SampleCurve_00582090(description.scaleCurve, t) * scale;
        float decalRotation = SampleCurve_00582090(description.rotationCurve, t) * rotationFactor + rotation;
        if (description.Flag(5))
        {
            decal = decalManager->AddRingDecal(description.texture, position, decalScale, decalRotation);
        }
        else if (textureObject)
        {
            decal = decalManager->AddDecal(textureObject, position, decalScale, decalRotation);
        }
        else
        {
            decal = decalManager->AddDecal(description.texture, position, decalScale, decalRotation);
        }
        if (decal == -1)
        {
            return;
        }
        cISTEOverlayManager::cDecalInfo info;
        decalManager->DecalInfo(decal, &info);
        info.aspectRatio = SampleCurve_00582090(description.aspectCurve, t) * aspectFactor;
        if (description.Flag(3))
        {
            info.repeatU = field_0x100 * description.field_0x58;
            info.repeatV = info.repeatU * info.aspectRatio;
        }
        else
        {
            info.repeatU = 1.0f;
            info.repeatV = 1.0f;
        }
        info.offsetU = description.offsetU;
        info.offsetV = description.offsetV;
        decalManager->UpdateDecalInfo(decal, info);
        if (description.Flag(1))
        {
            decalManager->SetOverlayFlags(decal, 1);
        }
        decalManager->SetOverlayAlpha(decal, opacityFactor * opacity * SampleCurve_00582090(description.opacityCurve, t));
        decalManager->SetOverlayColor(decal, SampleCurve_00582090(description.colorCurve, t));
        decalManager->SetOverlayDrawMode(decal, (cISTEOverlayManager::tDrawMode)description.drawMode);
        time = t;
        started = true;
    }
}
#pragma code_seg()
