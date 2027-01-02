// flags: o1
#include "cGZDBSegmentPackedFile.h"
#include "cIGZPersistResourceKeyFilter.h"
#include "cIGZPersistResourceKeyList.h"

#pragma code_seg(".text$0096F9AB")
uint32_t cGZDBSegmentPackedFile::GetResourceKeyList(cIGZPersistResourceKeyList *list, cIGZPersistResourceKeyFilter *filter)
{
	uint32_t count = 0;
	if (openFlags & 3)
	{
		for (RecordIndex::iterator it = recordIndex->begin(); it != recordIndex->end(); ++it)
		{
			cGZPersistResourceKey key(it->first.type, it->first.group, it->first.instance);
			if (it->first.type != 0xe86b1eef)
			{
				if (!filter)
				{
					if (list)
						list->Insert(key);
					++count;
				}
				else if (filter->IsKeyIncluded(key))
				{
					if (list)
						list->Insert(key);
					++count;
				}
			}
		}
	}
	return count;
}
#pragma code_seg()
