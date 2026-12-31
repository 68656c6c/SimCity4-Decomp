// flags: o1
#include "cGZDBSegmentPackedFile.h"

#pragma code_seg()
// records are stored little-endian: converting to host order is a no-op on x86,
// but the loop over the table survives
__forceinline uint32_t FileToHost(uint32_t v) { return v; }
__forceinline void RecordToHost(cGZDBSegmentPackedFile::HoleRecord &r) { r.position = FileToHost(r.position); r.size = FileToHost(r.size); }

#pragma code_seg(".text$0096FCE8")
bool cGZDBSegmentPackedFile::ReadHoleRecord()
{
	bool result = false;
	if (header.holeEntryCount != 0)
	{
		uint32_t *offset = &header.holeRecordOffset;
		uint32_t *start = &fileStartingOffset;
		cIGZFile *f = &file;
		if (f->SeekToPosition(*start + *offset) == *start + *offset)
		{
			HoleRecord *table = new HoleRecord[header.holeEntryCount];
			if (f->Read(table, header.holeEntryCount * 8))
			{
				uint32_t i;
				for (i = 0; i < header.holeEntryCount; i++)
					RecordToHost(table[i]);
				for (i = 0; i < header.holeEntryCount; i++)
					holes.insert(table[i]);
				if (VerifyHoleRecordIntegrity())
				{
					holesChanged = false;
					result = true;
				}
			}
			delete[] table;
		}
	}
	else
		result = true;
	return result;
}
#pragma code_seg()
