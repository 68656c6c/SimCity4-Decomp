#include "cIGZIStream.h"
typedef unsigned int uint32_t;

class cStoreBase
{
public:
	virtual void vfn_0x00();
	int field_0x04;
};
class cSaveGameObjectStore
{
public:
	virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
	virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c(); virtual void vfn_0x20();
	virtual int ReadGZSerializable(cIGZIStream *stream, cIGZUnknown **object, bool load);
};
// The function is an override of the second base. Names of class and function: names/mac64_pairs.tsv.
class cSC4COMSerializer : public cStoreBase, public cSaveGameObjectStore
{
public:
	virtual int ReadGZSerializable(cIGZIStream *stream, cIGZUnknown **object, bool load);

private:
	bool GetObject(cIGZUnknown **object, uint32_t instance, uint32_t classID);    // 0x005D2DD0
	bool LoadObject(cIGZUnknown *object, uint32_t instance, uint32_t classID);    // 0x005D4600
	// codegen-only: __forceinline; the binary expands it
	__forceinline bool Read(cIGZIStream *stream, cIGZUnknown **object, bool load)
	{
		uint32_t instance;
		stream->GetUint32(instance);
		if (instance)
		{
			uint32_t classID;
			stream->GetUint32(classID);
			if (!GetObject(object, instance, classID))
				return false;
			if (load)
				LoadObject(*object, instance, classID);
		}
		else
			*object = 0;
		// two returns instead of returning the test, found by trial
		if (!stream->GetError())
			return true;
		return false;
	}
	char pad_0x0c[0x28 - 0x0c];
	int mMode;                                                   // +0x28
	int field_0x2c;
	int field_0x30;
	void *mSegment;                                              // +0x34
};

// Reads the instance and the class of an object from the stream, finds the object and loads it when that is wanted.
#pragma code_seg(".text$005D4880")
int cSC4COMSerializer::ReadGZSerializable(cIGZIStream *stream, cIGZUnknown **object, bool load)
{
	// The copy has no sense of its own: without it cl assigns other registers. Found by trial; what the original had is unknown.
	cSC4COMSerializer *self = this;
	if (mSegment && self->mMode && self->Read(stream, object, load))
		return 1;
	return 0;
}
#pragma code_seg()
