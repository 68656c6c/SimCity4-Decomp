// cSC4AutomataManager::EnumAutomatonExemplar (Mac name), an enumeration callback: loads one exemplar and, if it has the wanted type, adds its data to the
// exemplar data list and files the index under each of its occupant groups.
// The group id is a local: 0x00513B72 stores it to its own slot and hands that address to find (0x00497520).
#include <vector>
#include <map>
#include "cIGZPersistResourceManager.h"
#include "cISCResExemplar.h"
#include "cSC4AutomataManager.h"

extern cIGZPersistResourceManager *DAT_00b43ca8_00513A60;

bool GetPropertyValue_00513A60(cISCPropertyHolder *properties, uint32_t property, uint32_t &value);   // 0x005FD480

// std::vector<uint32_t>, under a name of its own because this file calls the game's copy constructor at 0x00462F00
// and not the one the build has at 0x008FEC00
struct cExemplarIndexList_00513A60 : public std::vector<uint32_t>
{
	cExemplarIndexList_00513A60() {}
	// codegen-only: noinline with a visible body (only declared: 495 instead of 478 bytes). The body is not the game's:
	// 19 bytes that call the vector constructor, the game has 71.
	__declspec(noinline) cExemplarIndexList_00513A60(const cExemplarIndexList_00513A60 &other) : std::vector<uint32_t>(other) {}
};

#pragma code_seg(".text$00513A60")
void cSC4AutomataManager::EnumAutomatonExemplar(const cGZPersistResourceKey &key, void *param)
{
	cSC4AutomataManager *manager = static_cast<cSC4AutomataManager *>(param);
	typedef std::map<uint32_t, cExemplarIndexList_00513A60> GroupMap_00513A60;

	cISCResExemplar *exemplar;
	if (DAT_00b43ca8_00513A60->GetResource(key, 0xa52160f5, reinterpret_cast<void **>(&exemplar), 0, 0))
	{
		cISCPropertyHolder *properties = exemplar->AsISCPropertyHolder();
		uint32_t type = 0;
		if (GetPropertyValue_00513A60(properties, 0x10, type) && type == manager->exemplarType)
		{
			std::vector<tExemplarData> &records = manager->exemplarData;
			records.push_back(tExemplarData());
			tExemplarData &data = records.back();
			uint32_t index = records.size() - 1;
			data.exemplar = exemplar;
			exemplar->AddRef();
			manager->InitExemplarData(data, exemplar);

			GroupMap_00513A60 &exemplarDataMap = reinterpret_cast<GroupMap_00513A60 &>(manager->exemplarDataMap);
			for (uint32_t i = 0; i < data.groupCount; i++)
			{
				uint32_t group = data.groups[i];
				GroupMap_00513A60::iterator it = exemplarDataMap.find(group);
				if (it == exemplarDataMap.end())
				{
					std::pair<GroupMap_00513A60::iterator, bool> result = exemplarDataMap.insert(GroupMap_00513A60::value_type(group, cExemplarIndexList_00513A60()));
					if (result.second)
						it = result.first;
				}
				if (it != exemplarDataMap.end())
					it->second.push_back(index);
			}
		}
		exemplar->Release();
	}
}
#pragma code_seg()
