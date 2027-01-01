extern "C" double sqrt(double);
extern "C" double fabs(double);
#pragma intrinsic(sqrt, fabs)
#include <vector>
#include "cISC4City.h"
#include "cISC4LotManager.h"
#include "cISC4TrafficNetworkMap.h"
#include "cS3DTransform.h"
#include "cSC4Automaton.h"
extern const float DAT_00b09978_005080C0;   // 1.0f
extern float DAT_00b21ba4_005080C0;
__forceinline cS3DVector3 & Normalize(cS3DVector3 &self)
{
        float scale = DAT_00b09978_005080C0 / (float)sqrt(self.x * self.x + self.y * self.y + self.z * self.z);
        self.x *= scale; self.y *= scale; self.z *= scale;
        return self;
    }

void __cdecl FUN_0080b830_005080C0(const cS3DVector3 *direction, cS3DMatrix3 *rotation);
extern cISC4City *DAT_00b43cec_005080C0;
extern cISC4LotManager *DAT_00b43d08_005080C0;
__forceinline int FastFloor_005080C0(float x)
{
    float t = (x - 0.5f) + 12582912.0f;
    int i = *(int *)&t - 0x4B400000;
    int j = i + 1;
    if (x == (float)j) i = j;
    return i;
}
inline bool IsNaN_005080C0(float value)
{
    unsigned bits = *(unsigned *)&value;
    return (bits & 0x7f800000) == 0x7f800000 && (bits & 0x7fffff) != 0;
}
#pragma code_seg(".text$005080C0")
void cSC4Automaton::MoveTo(const cS3DVector3 *position, const cS3DVector3 *direction)
{
    cS3DMatrix3 rotation;
    bool turned = false;
    bool moved = false;
    if (direction && !IsNaN_005080C0(direction->y)
        && !((float)fabs(direction->x) < 0.00001f && (float)fabs(direction->y) < 0.00001f && (float)fabs(direction->z) < 0.00001f))
    {
        rotation = cS3DMatrix3(DAT_00b21ba4_005080C0);
        this->direction = *direction;
        this->direction = Normalize(this->direction);
        FUN_0080b830_005080C0(&this->direction, &rotation);
        for (std::vector<cIS3DModelInstanceAnimated *>::iterator it = models.begin(); it != models.end(); ++it)
        {
            cIS3DModelInstanceAnimated *model = *it;
            if (model)
            {
                cS3DTransform transform;
                model->GetTransform(transform);
                transform.SetRotation(rotation);
                model->SetTransform(transform);
            }
        }
        turned = true;
    }
    if (position)
    {
        if (position->x < 0.0f || position->z < 0.0f
            || position->x >= DAT_00b43cec_005080C0->SizeX() || position->z >= DAT_00b43cec_005080C0->SizeZ())
        {
            Remove(false);
            return;
        }
        this->position = *position;
        for (std::vector<cIS3DModelInstanceAnimated *>::iterator it = models.begin(); it != models.end(); ++it)
        {
            cIS3DModelInstanceAnimated *model = *it;
            if (model)
            {
                cS3DTransform transform;
                model->GetTransform(transform);
                transform.SetPosition(*position);
                model->SetTransform(transform);
            }
        }
        if (!CheckAutomataFlag(1) && (CheckAutomataFlag(0x400000) || CheckAutomataFlag(0x800000)))
        {
            cISC4LotManager *lots = DAT_00b43d08_005080C0;
            cISC4TrafficNetworkMap *networks = DAT_00b43cec_005080C0->GetTrafficNetwork();
            int cellX = FastFloor_005080C0(this->position.x * 0.0625f);
            int cellZ = FastFloor_005080C0(this->position.z * 0.0625f);
            if (CheckAutomataFlag(0x400000) && lots->GetLot(cellX, cellZ, false))
                Remove(false);
            else if (CheckAutomataFlag(0x800000) && networks->SafeGetTileInfoAtCell(cellX, cellZ))
                Remove(false);
        }
        moved = true;
    }
    if (turned || moved)
    {
        UpdateLighting();
        UpdateEffects();
    }
    FinishMove(moved, turned);
}
#pragma code_seg()
