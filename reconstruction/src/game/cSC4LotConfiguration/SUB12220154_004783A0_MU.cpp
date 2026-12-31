#include <vector>
#include "cSC4LotConfigurationObject.h"
// cSC4LotConfiguration::ConvertObjectArrayToProperties_004783A0 (004783A0)
typedef unsigned int uint32_004783A0;
class cISCPropertyHolder_004783A0;
void SetPropertyValue_004783A0(cISCPropertyHolder_004783A0 *holder, uint32_004783A0 property, const std::vector<uint32_004783A0> &values); // 0x5FE6B0

#pragma code_seg(".text$004783A0")
void ConvertObjectArrayToProperties_004783A0(cISCPropertyHolder_004783A0 *holder, std::vector<cSC4LotConfigurationObject> &objects)
{
    int written = 0;
    int count = objects.size();
    for (int i = 0; i < count; ++i)
    {
        cSC4LotConfigurationObject &object = objects[i];
        std::vector<uint32_004783A0> values;
        if (object.type != 3)
        {
            values.clear();
            values.push_back(object.type);
            values.push_back(object.levelOfDetail);
            if (object.hasRotationFlag)
                values.push_back(object.orientation | 0x80000000);
            else
                values.push_back(object.orientation);
            if (object.type != 1 || object.y < 0.0f)
                object.y = 0.0f;
            values.push_back((int)(object.x * 65536.0));
            values.push_back((int)(object.y * 65536.0));
            values.push_back((int)(object.z * 65536.0));
            values.push_back((int)(object.minimumX * 65536.0));
            values.push_back((int)(object.minimumZ * 65536.0));
            values.push_back((int)(object.maximumX * 65536.0));
            values.push_back((int)(object.maximumZ * 65536.0));
            values.push_back(object.id);
            values.push_back(object.objectID);
            for (int j = 0, idCount = object.parameters.size(); j < idCount; ++j)
                values.push_back(object.parameters[j]);
            SetPropertyValue_004783A0(holder, 0x88edc900 + written++, values);
        }
    }
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
