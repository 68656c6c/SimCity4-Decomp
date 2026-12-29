#include <string>
#include <ctype.h>
#include <stdlib.h>
#include "gzcom.h"
#include "cRZAutoRefCount.h"
#include "cRZString.h"
#define VP_(a,b) a##b
#define VP(a,b) VP_(a,b)
#define V1 virtual void VP(vslot,__COUNTER__)();
#define V4 V1 V1 V1 V1
#define V16 V4 V4 V4 V4
struct cS3DVector2_00592A10
{
    float x, y;
    cS3DVector2_00592A10() {}
    cS3DVector2_00592A10(float px, float py) : x(px), y(py) {}
};
extern float gUnsetComponent_00592A10;                 // 0x00B22C5C: value of an unset vector component, as in 0x0058F720
struct cS3DVector3_00592A10
{
    float x, y, z;
    cS3DVector3_00592A10() : x(gUnsetComponent_00592A10), y(gUnsetComponent_00592A10), z(gUnsetComponent_00592A10) {}   // stored for the prop position at 0x00592CB0
    cS3DVector3_00592A10(float px, float py, float pz) : x(px), y(py), z(pz) {}
    cS3DVector3_00592A10(const cS3DVector3_00592A10 &o) : x(o.x), y(o.y), z(o.z) {}
    cS3DVector3_00592A10 &operator=(const cS3DVector3_00592A10 &o) { x = o.x; y = o.y; z = o.z; return *this; }
    float &operator[](int i) { return (&x)[i]; }
};
struct cS3DMatrix3_00592A10
{
    cS3DVector3_00592A10 rows[3];
    // codegen-only: __forceinline because plain inline leaves a call here; the original expands it (as in 0x0058F720)
    __forceinline cS3DMatrix3_00592A10() {}
    void SetColumn(int i, const cS3DVector3_00592A10 &v) { rows[0][i] = v.x; rows[1][i] = v.y; rows[2][i] = v.z; }
    void SetIdentity()
    {
        SetColumn(0, cS3DVector3_00592A10(1.0f, 0.0f, 0.0f));
        SetColumn(1, cS3DVector3_00592A10(0.0f, 1.0f, 0.0f));
        SetColumn(2, cS3DVector3_00592A10(0.0f, 0.0f, 1.0f));
    }
};
// codegen-only: __forceinline on the transform helpers, because plain inline leaves calls
// (tested); the original has them expanded.
struct cS3DTransform_00592A10
{
    unsigned char changeCount;     // +0x0
    unsigned char changeFlags;     // +0x1; 1: moved
    cS3DMatrix3_00592A10 rotation;       // +0x4
    cS3DVector3_00592A10 position;          // +0x28
    float scale;            // +0x34
    __forceinline cS3DTransform_00592A10()
    {
        rotation.SetIdentity();
        scale = 1.0f;
        position.x = 0; position.y = 0; position.z = 0;
        changeFlags = 0;
        changeCount = 0;
    }
    __forceinline void SetTranslation(const cS3DVector3_00592A10 &p)
    {
        position = p;
        changeFlags |= 1;
        ++changeCount;
    }
};
class cRZCmdLine : public cIGZUnknown
{
public:
    virtual int argc() const;                       // +0x0c
    virtual const char *argv(int index) const;      // +0x10
    V4 V4 V1
    virtual bool EraseArgument(int index);          // +0x38
    V1
    virtual const cRZString &operator[](int index) const; // +0x40, cRZCmdLine
};
struct cLockable_00592A10 { V1 V1 V1 virtual void Lock(); virtual void Unlock(); };   // +0x0c, +0x10
struct cISC4VisualEffect : cIGZUnknown
{
    virtual void Start(int transition);      // +0x0c
    virtual void Stop(int transition);       // +0x10
    V1 V1 V1
    virtual void SetTransform(const cS3DTransform_00592A10 &transform);   // +0x20
    V1 V1 V1
    virtual void SetParameter(int id, const float *values, int count);   // +0x30
};
struct cEffectResource_00592A10 : cIGZUnknown { V1 V1 virtual void Apply(cLockable_00592A10 *target); };   // +0x14
struct cISC4Occupant { V4 V4 V1 virtual void SetPosition(const cS3DVector3_00592A10 &position); };   // +0x24
struct cISC4PropOccupantVisualEffect : cIGZUnknown
{
    virtual cISC4Occupant *AsOccupant();     // +0x0c
    V1 V1
    virtual void vfn_0x18(const char *name);   // the meaning is not proven
    virtual void vfn_0x1c(int value);
};
struct cIGZCOM { V1 V1 V1 virtual bool GetClassObject(unsigned clsid, unsigned iid, void **object); };   // +0x0c
struct cResourceKey_00592A10 { unsigned type, group, instance; cResourceKey_00592A10(unsigned t, unsigned g, unsigned i) : type(t), group(g), instance(i) {} };
struct cIGZPersistResourceManager { V4 virtual bool GetResource(const cResourceKey_00592A10 &key, unsigned iid, void **object, unsigned flags, void *context); };   // +0x10
struct cISC4View3DWin { V16 V16 V4 V4 V4 V1 virtual void SetErrorReportString(const char *text); };   // +0xb4
struct cISC4OccupantManager { V16 V4 virtual bool InsertOccupant(cISC4Occupant *occupant, int flags); };   // +0x50
struct cEffectReplay_00592A10 { V1 virtual void Toggle(); };   // +0x04
struct cEffectFile_00592A10 { V4 V4 virtual bool IsRecording(); V1 virtual const char *GetFileName(); };   // +0x20, +0x28
class cSC4EffectMaps { public: void ClearMaps(); };   // 0x586700
typedef cRZAutoRefCount<cISC4VisualEffect> cEffectPtr_00592A10;
struct cEffectPtrVector_00592A10
{
    cEffectPtr_00592A10 *first, *last, *limit;
    unsigned size() const { return last - first; }
    cEffectPtr_00592A10 &operator[](unsigned i) { return first[i]; }
    void resize(unsigned count);             // 0x4C1390
};
extern cISC4View3DWin *gView3DWin_00592A10;           // 0x00B43DC4
extern cIGZPersistResourceManager *gResourceManager_00592A10; // 0x00B43CA8
extern cISC4OccupantManager *gOccupantManager_00592A10;   // 0x00B43D0C
cIGZCOM *RZGetCOM();                          // 0x90DDF1
double RZStringToDoubleA_00592A10(const char *text);    // 0x90FC5B
struct cEffectRect_00592A10 { int left, top, right, bottom; };
// 0x43FB60. Its body is visible here: with a declaration only, cl stores rect.bottom before it loads the effect (0x00592F67).
inline void SetEffectRect_00592A10(cISC4VisualEffect *effect, const cEffectRect_00592A10 &rect)
{
    float values[4];
    values[0] = (float)rect.left;
    values[1] = (float)rect.top;
    values[2] = (float)rect.right;
    values[3] = (float)rect.bottom;
    effect->SetParameter(12, values, 4);
}
// codegen-only: the getter; with the global used directly rel is 0.033
inline cISC4OccupantManager *GetOccupantManager_00592A10() { return gOccupantManager_00592A10; }
inline void ShowMessage_00592A10(const char *text) { if (gView3DWin_00592A10) gView3DWin_00592A10->SetErrorReportString(text); }
class cSC4EffectsManager
{
public:
    V1 V4
    virtual bool HasVisualEffect(const char *name);  // +0x14
    V1
    virtual bool CreateVisualEffect(const char *name, cISC4VisualEffect **effect);   // +0x1c
    char pad_0x4[0x90];
    cLockable_00592A10 lock;                          // +0x94
    char pad_0x98[0xc78 - 0x98];
    cEffectFile_00592A10 *recordFile;                 // +0xc78
    cEffectReplay_00592A10 *recorder;                 // +0xc7c
    char pad_0xc80[0xd98 - 0xc80];
    cSC4EffectMaps *maps;                    // +0xd98
    bool showMaps;                           // +0xd9c
    char pad_0xd9d[0xdd0 - 0xd9d];
    cEffectPtrVector_00592A10 cheatEffects;           // +0xdd0
    char pad_0xddc[0xde4 - 0xddc];
    cS3DVector2_00592A10 cheatPosition;                      // +0xde4
    void KillOrphanedEffects();              // 0x58DCE0
    cS3DVector3_00592A10 SurfacePointTo3D(const cS3DVector2_00592A10 &point);   // 0x58DE30
    bool DoEffectCheat(cRZCmdLine *arguments);
};
#pragma code_seg(".text$00592A10")
bool cSC4EffectsManager::DoEffectCheat(cRZCmdLine *arguments)
{
    unsigned index = 0;
    if (arguments->argc() > 0)
    {
        // the same std operator== 0x418A40 as below; cl expands the first use only, as in the original
        if ((*arguments)[0] == "kill")
        {
            KillOrphanedEffects();
            return true;
        }
        if ((*arguments)[0] == "save")
        {
            recorder->Toggle();
            if (!recordFile->IsRecording())
            {
                ShowMessage_00592A10(recordFile->GetFileName());
                return true;
            }
            ShowMessage_00592A10(0);
            return true;
        }
        if ((*arguments)[0] == "load")
        {
            cResourceKey_00592A10 key(0xea5118b0, 0xea5118b1, 1);
            cRZAutoRefCount<cEffectResource_00592A10> resource;
            gResourceManager_00592A10->GetResource(key, 0xca51189b, reinterpret_cast<void **>(&resource.p), 0, 0);
            lock.Lock();
            resource->Apply(&lock);
            lock.Unlock();
            return true;
        }
        if ((*arguments)[0] == "showMaps")
        {
            showMaps = !showMaps;
            return true;
        }
        if ((*arguments)[0] == "clearMaps")
        {
            maps->ClearMaps();
            return true;
        }
        if ((*arguments)[0] == "prop")
        {
            cRZAutoRefCount<cISC4PropOccupantVisualEffect> prop;
            RZGetCOM()->GetClassObject(0x2977aa49, 0x9820792, prop.AsPPVoid());
            if (prop)
            {
                if (arguments->argc() > 1)
                    prop->vfn_0x18((*arguments)[1].ToChar());
                else
                    prop->vfn_0x18("pothole");
                cS3DVector3_00592A10 position;
                if (arguments->argc() > 3)
                    position = SurfacePointTo3D(cS3DVector2_00592A10((float)RZStringToDoubleA_00592A10(arguments->argv(2)), (float)RZStringToDoubleA_00592A10(arguments->argv(3))));
                else
                    position = SurfacePointTo3D(cheatPosition);
                prop->AsOccupant()->SetPosition(position);
                GetOccupantManager_00592A10()->InsertOccupant(prop->AsOccupant(), 0);
                prop->vfn_0x1c(1);
            }
            return true;
        }
        if (arguments->argc() != 0 && isdigit(*arguments->argv(0)))
        {
            index = atoi(arguments->argv(0));
            arguments->EraseArgument(0);
        }
    }
    if (index >= cheatEffects.size())
    {
        cheatEffects.resize(index + 1);
    }
    else if (cheatEffects[index])
    {
        // the original compares the two pointers here too (0x00592E0B), not the text
        if (arguments->argc() > 0 && arguments->argv(0) == "softStop")
        {
            cheatEffects[index]->Stop(0);
            arguments->EraseArgument(0);
        }
        else
        {
            cheatEffects[index]->Stop(1);
        }
    }
    if (arguments->argc() < 1)
    {
        return false;
    }
    if (!HasVisualEffect(arguments->argv(0)))
    {
        ShowMessage_00592A10("No such effect");
        return true;
    }
    if (!CreateVisualEffect(arguments->argv(0), reinterpret_cast<cISC4VisualEffect **>(cheatEffects[index].AsPPVoid())))
    {
        return true;
    }
    if (arguments->argc() > 4)
    {
        cEffectRect_00592A10 rect;
        rect.left = (int)RZStringToDoubleA_00592A10((*arguments)[1].ToChar());
        rect.top = (int)RZStringToDoubleA_00592A10((*arguments)[2].ToChar());
        rect.right = (int)RZStringToDoubleA_00592A10((*arguments)[3].ToChar());
        rect.bottom = (int)RZStringToDoubleA_00592A10((*arguments)[4].ToChar());
        SetEffectRect_00592A10(cheatEffects[index], rect);
    }
    else
    {
        if (arguments->argc() > 3)
        {
            cS3DTransform_00592A10 transform;
            cS3DVector3_00592A10 pos;
            pos.x = (float)RZStringToDoubleA_00592A10(arguments->argv(1));
            pos.y = (float)RZStringToDoubleA_00592A10(arguments->argv(2));
            pos.z = (float)RZStringToDoubleA_00592A10(arguments->argv(3));
            transform.SetTranslation(pos);
            cheatEffects[index]->SetTransform(transform);
        }
        else
        {
            cS3DTransform_00592A10 transform;
            cS3DVector3_00592A10 pos;
            if (arguments->argc() > 2)
                pos = SurfacePointTo3D(cS3DVector2_00592A10((float)RZStringToDoubleA_00592A10(arguments->argv(1)), (float)RZStringToDoubleA_00592A10(arguments->argv(2))));
            else
                pos = SurfacePointTo3D(cheatPosition);
            pos.y += 4.0f;
            transform.SetTranslation(pos);
            cheatEffects[index]->SetTransform(transform);
        }
    }
    cheatEffects[index]->Start(0);
    ShowMessage_00592A10(0);
    return true;
}
#pragma code_seg()
