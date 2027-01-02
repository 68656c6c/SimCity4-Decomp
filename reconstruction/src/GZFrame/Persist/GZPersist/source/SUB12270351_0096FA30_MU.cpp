// flags: o1
#include "cGZDBSegmentPackedFile.h"

#pragma code_seg(".text$0096FA30")
bool cGZDBSegmentPackedFile::GetRecordCompressed(const cGZPersistResourceKey &key)
{
	cRZCriticalSectionHolder lock(criticalSection);
	return compressedRecords.find(key) != compressedRecords.end();
}
#pragma code_seg()
