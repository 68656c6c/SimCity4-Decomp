#include <hash_map>
#include "cIGZIStream.h"
#include "cSC4AutomataManager.h"

cIGZIStream *ReadBool_0050FEB0(cIGZIStream *stream, bool &value);   // 0x005D9FA0
bool ReadObject_0050FEB0(cIGZIStream *stream, uint32_t interfaceID, void **object, int option);   // 0x005D9730

typedef std::hash_map<uint32_t, int32_t> tGroupCounts_0050FEB0;

#pragma code_seg(".text$0050FEB0")
// reads the saved state; version 7 and later are not known
bool cSC4AutomataManager::ReadInternal(cIGZIStream &stream, uint16_t version)
{
	if (version > 6)
		return false;
	isLoaded = true;
	stream.GetSint32(maxAutomata);
	ReadBool_0050FEB0(&stream, isActive);
	ReadBool_0050FEB0(&stream, field_0xa3d);
	stream.GetUint32(automataCount);
	automata.clear();
	for (uint32_t i = 0; i < automataCount; i++)
	{
		// (the binary has this in a register before the list node is allocated: a converted value, not a reference)
		void *object = 0;
		ReadObject_0050FEB0(&stream, 0xa9b40f05, &object, 0);
		automata.push_back(static_cast<cISC4Automaton *>(object));
	}
	if (version > 4)
	{
		uint32_t count;
		stream.GetUint32(count);
		sourceBuildingCounts.clear();
		for (uint32_t i = 0; i < count; i++)
		{
			uint32_t group;
			int32_t groupCount;
			stream.GetUint32(group);
			stream.GetUint32(reinterpret_cast<uint32_t &>(groupCount));
			sourceBuildingCounts.insert(tGroupCounts_0050FEB0::value_type(group, groupCount));
		}
		needsRecount = version < 6;
	}
	else
		needsRecount = true;
	return true;
}
#pragma code_seg()
