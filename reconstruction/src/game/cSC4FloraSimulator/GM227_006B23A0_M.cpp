#include "cSC4FloraSimulator.h"

// Only its use here shows it: one function in slot 3. The name of the class is in the Mac symbol of GetFloraTypesByFilter(), that of the function is ours.
class cISC4FloraTypeFilter : public cIGZUnknown
{
public:
	virtual bool IsFloraTypeIncluded(uint32_t type) = 0;
};

#pragma code_seg(".text$006B23A0")
uint32_t cSC4FloraSimulator::GetFloraTypesByFilter(std::hash_set<unsigned long> &types, cISC4FloraTypeFilter *filter)
{
	int count = 0;
	std::map<uint32_t, cSC4StaticFloraData *>::iterator it = mFloraDataMap.begin();
	std::map<uint32_t, cSC4StaticFloraData *>::iterator end = mFloraDataMap.end();
	for (; it != end; ++it)
	{
		unsigned long type = it->first;
		if (!filter || filter->IsFloraTypeIncluded(type))
		{
			types.insert(type);
			count++;
		}
	}
	return count;
}
#pragma code_seg()
