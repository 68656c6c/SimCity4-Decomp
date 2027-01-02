// flags: o1
#include "cGZDBSegmentPackedFile.h"

#pragma code_seg(".text$0096EF83")
bool cGZDBSegmentPackedFile::WriteHoleRecord()
{
	bool result = true;
	if ((openFlags & 3) && (openFlags & 2) && holesChanged)
	{
		if (holes.size() != header.holeEntryCount)
		{
			result = FreeSpace(header.holeRecordOffset, header.holeRecordSize);
			if (result && holes.size() != 0)
			{
				header.holeRecordSize = holes.size() * 8;
				result = AllocateSpace(header.holeRecordOffset, header.holeRecordSize);
			}
		}
		if (result)
		{
			uint32_t count = holes.size();
			if (count == 0)
			{
				header.holeRecordOffset = 0;
				header.holeEntryCount = 0;
				header.holeRecordSize = 0;
			}
			else
			{
				header.holeRecordSize = holes.size() * 8;
				header.holeEntryCount = holes.size();
				HoleRecord *table = new HoleRecord[holes.size()];
				HoleSet::iterator hole = holes.begin(), end = holes.end();
				if (hole != end)
				{
					HoleRecord *cursor = table;
					do
					{
						*cursor = *hole;
						++hole;
						++cursor;
					} while (hole != end);
				}
				result = WriteFileSpan(table, header.holeRecordOffset, header.holeRecordSize);
				delete table;
			}
		}
		else
		{
			header.holeRecordOffset = 0;
			header.holeEntryCount = 0;
			header.holeRecordSize = 0;
		}
		holesChanged = false;
	}
	return result;
}

#pragma code_seg()
