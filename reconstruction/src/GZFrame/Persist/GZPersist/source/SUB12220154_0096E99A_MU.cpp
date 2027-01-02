// flags: o1
#include "cGZDBSegmentPackedFile.h"

extern uint32_t gDBPFSignature;   // 0x00B6363C
extern "C" long __cdecl time(long *);   // 0x009EFB59

#pragma code_seg(".text$0096E99A")
bool cGZDBSegmentPackedFile::WriteEmptyHeaderRecord()
{
	memset(&header, 0, sizeof(header));
	header.signature = gDBPFSignature;
	header.majorVersion = 1;
	header.minorVersion = 0;
	header.currentUserVersionMajor = nextUserVersionMajor;
	header.currentUserVersionMinor = nextUserVersionMinor;
	header.reserved0 = 0;
	header.timestampCreated = time(NULL);
	header.timestampModified = time(NULL);
	header.indexMajorVersion = 7;
	header.indexEntryCount = 0;
	header.indexRecordOffset = 0;
	header.indexTableSize = 0;
	header.holeEntryCount = 0;
	header.holeRecordOffset = 0;
	header.holeRecordSize = 0;
	bool result = WriteHeaderRecord();
	if (result)
		result = file.SetLength(sizeof(header));
	return result;
}
#pragma code_seg()
