// flags: o1
// cGZDBSegmentPackedFile: a database segment stored in one packed file (a
// cRZFile member), guarded by a critical section. Method set follows Scion.
#include <vector>
#include <set>
#include <utility>
#include "cRZFile.h"
#include "tDBPFHeader.h"
#include "tHashIterator.h"
#include "cGZDBSegmentPackedFile.h"

typedef void *HANDLE;

inline bool operator!=(const tHashIterator &a, const tHashIterator &b)
{
	return a.node != b.node;
}

extern uint32_t gDBPFSignature;   // 0x00B6363C
extern "C" long __cdecl time(long *);   // 0x009EFB59

#pragma code_seg(".text$0096E37B")
bool cGZDBSegmentPackedFile::WriteHeaderRecord()
{
	bool result = false;
	if (openFlags & 2)
	{
		cIGZFile *f = &file;
		if (f->IsOpen() && f->SeekToPosition(fileStartingOffset) == fileStartingOffset)
		{
			tDBPFHeader w = header;
			w.signature = gDBPFSignature;
			w.majorVersion = 1;
			w.minorVersion = 0;
			w.currentUserVersionMinor = nextUserVersionMinor;
			w.timestampModified = time(0);
			if (f->Write(&w, sizeof(w)))
				result = true;
		}
	}
	return result;
}

#pragma code_seg(".text$0096E407")
bool cGZDBSegmentPackedFile::VerifyHeaderRecordIntegrity()
{
	bool result = false;
	if (header.signature == gDBPFSignature && header.majorVersion <= 1 && header.indexEntryCount < 0x7FFFFFF)
	{
		cIGZFile *f = &file;
		if (header.indexRecordOffset < (uint32_t)f->Length() && header.indexRecordOffset + header.indexTableSize <= (uint32_t)f->Length()
			&& header.holeEntryCount < 0x7FFFFFF && header.holeRecordOffset < (uint32_t)f->Length()
			&& header.holeRecordOffset + header.holeRecordSize <= (uint32_t)f->Length())
			result = true;
	}
	return result;
}

#pragma code_seg(".text$0096E49D")
bool cGZDBSegmentPackedFile::VerifyHoleRecordIntegrity()
{
	bool ok = true;
	if (header.holeRecordOffset != 0)
	{
		if (header.holeRecordOffset < 0x60 || header.holeRecordOffset >= (uint32_t)static_cast<cIGZFile &>(file).Length())
			ok = false;
	}
	if (header.holeEntryCount != header.holeRecordSize / 8)
		ok = false;
	return ok;
}

#pragma code_seg()
