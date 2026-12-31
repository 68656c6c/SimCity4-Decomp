#include <vector>
#include "cISC4LotConfiguration.h"
#include "cSC4LotConfigurationObject.h"
class cISC4Lot_006C7860;
class cISC4Occupant_006C7860;
typedef std::vector<cSC4LotConfigurationObject> tObjectArray_006C7860;
class cSC4LotDeveloper_006C7860 {
public:
    cISC4Occupant_006C7860* CreateLotProp_006C7860(cISC4Lot_006C7860* lot, int index);               // 0x6C6D70
    void CreateLotProps(cISC4Lot_006C7860* lot, cISC4LotConfiguration* configuration, int unused);
};
#pragma code_seg(".text$006C7860")
void cSC4LotDeveloper_006C7860::CreateLotProps(cISC4Lot_006C7860* lot, cISC4LotConfiguration* configuration, int unused)
{
    tObjectArray_006C7860* objects = reinterpret_cast<tObjectArray_006C7860 *>(configuration->GetLotConfigurationObjectArray());
    if (objects) {
        for (int i = 0, count = objects->size(); i < count; i++) {
            const cSC4LotConfigurationObject* object = &(*objects)[i];
            if (object->type == 1 && !(object->levelOfDetail & 1))
                CreateLotProp_006C7860(lot, i);
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
