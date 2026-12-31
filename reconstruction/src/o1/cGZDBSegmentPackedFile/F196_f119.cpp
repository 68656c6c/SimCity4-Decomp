// flags: o1
#include "cGZDBSegmentPackedFile.h"

extern uint32_t gDBPFSignature;   // 0x00B6363C

class tSegPtr
{
public:
	tSegPtr(cGZDBSegmentPackedFile *p);   // 0x0096E773
	cGZDBSegmentPackedFile *ptr;
};

// Adds a reference to a new object and returns it; the caller releases it.
__forceinline cGZDBSegmentPackedFile *AddReference(cGZDBSegmentPackedFile *object)
{
	tSegPtr reference(object);
	return reference.ptr;
}

#pragma code_seg(".text$009728D5")
uint32_t FindFileStartingOffset(const cIGZString &path, bool create)
{
	uint32_t result = (uint32_t)-1;
	cRZFile file(path);
	if (file.Open(1, 2, 1))
	{
		uint32_t signature = 0;
		file.SeekToBegin();
		if (file.Read(&signature, 4))
		{
			if (signature == gDBPFSignature)
				result = 0;
			else if (create)
			{
				cGZDBSegmentPackedFile *seg = AddReference(new cGZDBSegmentPackedFile);
				seg->Init();
				seg->SetPath(path);
				result = seg->FindHeaderRecord();
				seg->Release();
			}
		}
		file.Close();
	}
	return result;
}

#pragma code_seg()
