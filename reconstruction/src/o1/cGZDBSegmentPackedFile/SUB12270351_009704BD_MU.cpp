// flags: o1
#include "cGZDBSegmentPackedFile.h"
#include "cIGZPersistDBSerialRecord.h"

// the segment's record, as far as it is used here (it has no header yet)
class cGZDBRecordPackedFile : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
};

#pragma code_seg(".text$009704BD")
uint32_t cGZDBSegmentPackedFile::DoReadRecord(const cGZPersistResourceKey &key, void *data, uint32_t &length)
{
	uint32_t result = (uint32_t)-1;
	uint32_t bytesRead = 0;
	if ((openFlags & 3) && (openFlags & 1))
	{
		if (openFlags & 2)
		{
			OpenRecordMap::iterator openRecord = openRecords.find(key);
			if (openRecord != openRecords.end())
			{
				// the cast changes nothing: it names the class whose bases are used here
				if (static_cast<cGZDBRecordPackedFile *>(openRecord->second)->GetAccessFlags() & 2)
				{
					length = 0;
					return (uint32_t)-1;
				}
			}
		}
		RecordIndex::iterator info = recordIndex->find(key);
		if (info != recordIndex->end())
		{
			const RecordDataInfo &span = info->second;
			if (data)
			{
				if (compressedRecords.find(key) != compressedRecords.end())
				{
					uint8_t *decompressedData = static_cast<uint8_t *>(data);
					if (DecompressRecord(key, decompressedData, length))
						bytesRead = length;
				}
				else
				{
					uint32_t recordSize = span.size;
					uint32_t bufferSize = length;
					uint32_t size = std::min(bufferSize, recordSize);
					if (file.SeekToPosition(fileStartingOffset + span.position) == fileStartingOffset + span.position && file.Read(data, size))
						bytesRead = size;
				}
				length = bytesRead;
				result = bytesRead;
			}
			else
			{
				if (compressedRecords.find(key) != compressedRecords.end())
				{
					length = 0;
					result = GetCompressedValue(key);
				}
				else
				{
					length = 0;
					result = span.size;
				}
			}
		}
	}
	length = bytesRead;
	return result;
}
#pragma code_seg()
