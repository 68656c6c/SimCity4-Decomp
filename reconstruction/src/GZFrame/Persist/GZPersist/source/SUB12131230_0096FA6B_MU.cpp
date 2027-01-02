// flags: o1
#include <list>
#include "cGZDBSegmentPackedFile.h"
#include "cIGZPersistDBSerialRecord.h"

// the segment's record, as far as it is used here (it has no header yet)
class cGZDBRecordPackedFile : public cIGZPersistDBSerialRecord, public cIGZPersistDBRecord
{
};

#pragma code_seg(".text$0096FA6B")
bool cGZDBSegmentPackedFile::CloseOpenRecords()
{
    bool result = false;
    if (openFlags & 3)
    {
        if (!openRecords.empty())
        {
            std::list<cIGZPersistDBRecord *> pending;
            for (OpenRecordMap::iterator it = openRecords.begin(), end = openRecords.end(); it != end; ++it)
            {
                // the cast changes nothing: it names the class whose bases are used here
                cIGZPersistDBRecord *base = static_cast<cGZDBRecordPackedFile *>(it->second);
                base->AddRef();
                pending.push_back(base);
            }
            for (std::list<cIGZPersistDBRecord *>::iterator i = pending.begin(); i != pending.end(); ++i)
            {
                cIGZPersistDBRecord *rec = *i;
                CloseRecord(&rec);
            }
        }
        result = true;
    }
    return result;
}
#pragma code_seg()
