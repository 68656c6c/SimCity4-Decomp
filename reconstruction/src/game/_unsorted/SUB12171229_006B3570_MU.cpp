#include "cSC4FloraSimulator.h"
#include "cSC4StaticFloraData.h"

typedef std::map<uint32_t, cSC4StaticFloraData *> tFloraDataMap;
struct tFamilyTypes_006B3570 : std::vector<unsigned long>
{
	tFamilyTypes_006B3570() {}
	__declspec(noinline) tFamilyTypes_006B3570(const tFamilyTypes_006B3570 &other) : std::vector<unsigned long>(other) {}   // called in the code, not expanded
};
typedef std::map<unsigned long, tFamilyTypes_006B3570> tFloraFamilyMap;

#pragma code_seg(".text$006B3570")
bool cSC4FloraSimulator::AddStaticFloraData(cSC4StaticFloraData *data)
{
	tFloraFamilyMap &floraFamilyMap = reinterpret_cast<tFloraFamilyMap &>(mFloraFamilyMap);
	uint32_t type = data->type;
	if (mFloraDataMap.find(type) == mFloraDataMap.end())
	{
		mFloraDataMap.insert(tFloraDataMap::value_type(type, data));
		mFloraTypeArray.push_back(type);
		data->AddRef();
		int familyCount = data->families.size();
		for (int i = 0; i < familyCount; i++)
		{
			unsigned long family = data->families[i];
			tFloraFamilyMap::iterator it = floraFamilyMap.find(family);
			if (it == floraFamilyMap.end())
			{
				tFloraFamilyMap::value_type entry(family, tFamilyTypes_006B3570());
				floraFamilyMap.insert(entry);
				it = floraFamilyMap.find(family);
			}
			it->second.push_back(reinterpret_cast<unsigned long &>(type));
		}
		tFloraDataMap::iterator it = mFloraDataMap.begin(), end = mFloraDataMap.end();
		data->firstClusterType = type;
		for (; it != end; ++it)
		{
			if (it->second->nextClusterType == type)
				data->firstClusterType = it->second->nextClusterType;
			if (it->second->firstClusterType == data->nextClusterType)
				it->second->firstClusterType = type;
		}
		return true;
	}
	return false;
}
#pragma code_seg()
