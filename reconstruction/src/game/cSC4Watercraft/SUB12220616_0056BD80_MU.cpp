// cSC4Watercraft_0056BD80: move a docked craft away from its dock (class shape inferred; offsets from the asm).
#include <math.h>
#include "cISTETerrain.h"
#include "cS3DVector3.h"
#pragma intrinsic(sqrt)
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
extern float g_zero_b22a80_0056BD80;          // 0x00B22A80
extern const float g_one_b0a18c_0056BD80;     // 0x00B0A18C (1.0f)
__forceinline cS3DVector3 Normalized(const cS3DVector3 &vector)
{ float inv = g_one_b0a18c_0056BD80 / vector.Length(); return cS3DVector3(vector.x * inv, vector.y * inv, vector.z * inv); }

__forceinline void Normalize(cS3DVector3 &vector)
{ vector *= g_one_b0a18c_0056BD80 / vector.Length(); }

template <class T> __forceinline T Clamp_0056BD80(T value, T low, T high) { return value < low ? low : (value > high ? high : value); }
struct cDockOccupant_0056BD80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void GetPosition(cS3DVector3 *position); };              // +0x20
struct cWaterRouter_0056BD80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10();
    virtual int GetRegion(cS3DVector3 *position); };                  // +0x14
struct cCityServices_0056BD80 { V16 V16 V1 virtual cWaterRouter_0056BD80 *GetWaterRouter(); };                  // +0x84
struct cISC4WaterMap_0056BD80 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual bool CanMoveTo(cS3DVector3 position, int mode, int region); };   // +0x1c
extern cCityServices_0056BD80 *g_b43cec_0056BD80;
extern cISC4WaterMap_0056BD80 *g_b43cf0_0056BD80;
extern cISTETerrain *g_b43cf4_0056BD80;
inline cISC4WaterMap_0056BD80 *WaterMap_0056BD80() { return g_b43cf0_0056BD80; }
struct cSC4Watercraft_0056BD80
{
	V16
	virtual void SetPosition_0056BD80(const cS3DVector3 *position, void *orientation);                 // +0x40
	virtual float GetRadius_0056BD80();                                                               // +0x44
	V16 V16 V1 V1
	virtual void PlayAnim_0056BD80(int anim, int arg1, float duration, int loops, int arg4, int arg5, int arg6);  // +0xd0
	char pad_0x4[0x3c];
	cS3DVector3 position;            // +0x40
	char pad_0x4c[0xc];
	char orientation[0x2e8 - 0x58];  // +0x58
	cS3DVector3 renderPosition;      // +0x2e8
	cS3DVector3 targetPosition;      // +0x2f4
	cS3DVector3 renderHeading;       // +0x300
	cS3DVector3 targetHeading;       // +0x30c
	cDockOccupant_0056BD80 *dock;             // +0x318
	char pad_0x31c[0x340 - 0x31c];
	bool atDock;                     // +0x340
	char pad_0x341[0x3e0 - 0x341];
	float speed;                     // +0x3e0
	bool Engine_MovementPossible_0056BD80();  // 0x005698E0
	bool OnLand_0056BD80();                   // 0x00567DF0
	bool DoUndockingTick(float dt);
};
#pragma code_seg(".text$0056BD80")
bool cSC4Watercraft_0056BD80::DoUndockingTick(float dt)
{
    if (!Engine_MovementPossible_0056BD80())
    {
        return false;
    }
    int region;
    if (atDock && dock)
    {
        cS3DVector3 dockPosition(g_zero_b22a80_0056BD80);
        dock->GetPosition(&dockPosition);
        region = g_b43cec_0056BD80->GetWaterRouter()->GetRegion(&dockPosition);
    }
    if (!(WaterMap_0056BD80()->CanMoveTo(position, 2, region)) || !dock)
    {
        return false;
    }
    cS3DVector3 origin(g_zero_b22a80_0056BD80);
    dock->GetPosition(&origin);
    origin.y = g_b43cf4_0056BD80->GetSeaLevel();
    cS3DVector3 offset = position - origin;
    offset.y = 0;
    cS3DVector3 away = Normalized(offset);
    float distance = (position - origin).Length();
    float clearance = GetRadius_0056BD80() * 2.0f;
    cS3DVector3 target = away * clearance + origin;
    target.y = g_b43cf4_0056BD80->GetSeaLevel();
    if (OnLand_0056BD80())
    {
        PlayAnim_0056BD80(0x48, 0, -1.0f, 0, 0, 0, 0);
    }
    if (distance < clearance)
    {
        float maxStep = dt * speed;
        cS3DVector3 delta = target - position;
        delta.y = 0;
        float remaining = delta.Length();
        if (!(remaining < 1.0f))
        {
            float step = Clamp_0056BD80(remaining, 0.0f, maxStep);
            if (remaining != 0.0f)
            {
                Normalize(delta);
                delta *= step;
                position += delta;
                position.y = g_b43cf4_0056BD80->GetSeaLevel();
            }
            renderPosition = targetPosition;
            renderHeading = targetHeading;
            SetPosition_0056BD80(&position, orientation);
            return true;
        }
    }
    return false;
}
#pragma code_seg()
