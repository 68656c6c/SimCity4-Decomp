// flags: o1
// cGZPersistSurveyorWriter (clsid 0xBB194C78, vtable 0x00AD9FF0): the first pass
// of writing a resource. It is a writer that writes nothing (every write
// method does nothing) but collects the objects a resource refers to and the
// other resources those objects live in, so the real writer can number them.
// Layout (inferred): reference count +4, the real output stream +8, the
// resource being surveyed +0xC, the dependent resources +0x10 and their
// indices +0x1C, the object references +0x28 and their indices +0x34.
#include <deque>
#include <vector>
#include <map>
#include <stddef.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cRZAutoRefCount.h"
#include "cIGZOStream.h"
#include "cIGZPersistResource2.h"
#include "cIGZPersistSerializableReferent.h"
#include "cIGZPersistSurveyorWriter.h"

class cGZPersistSurveyorWriter : public cIGZPersistSurveyorWriter
{
public:
	cGZPersistSurveyorWriter();   // 0x0098158E
	virtual ~cGZPersistSurveyorWriter();

	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();

	virtual void WriteRoot(cIGZPersistResource2 const *resource, cIGZOStream *stream);
	virtual void WriteBool(char const *name, bool value);
	virtual void WriteSint8(char const *name, int8_t value);
	virtual void WriteUint8(char const *name, uint8_t value);
	virtual void WriteSint16(char const *name, int16_t value);
	virtual void WriteUint16(char const *name, uint16_t value);
	virtual void WriteSint32(char const *name, int32_t value);
	virtual void WriteUint32(char const *name, uint32_t value);
	virtual void WriteFloat32(char const *name, float value);
	virtual void WriteFloat64(char const *name, double value);
	virtual void WriteBoolArray(char const *name, bool const *array, uint32_t length);
	virtual void WriteSint8Array(char const *name, int8_t const *array, uint32_t length);
	virtual void WriteUint8Array(char const *name, uint8_t const *array, uint32_t length);
	virtual void WriteSint16Array(char const *name, int16_t const *array, uint32_t length);
	virtual void WriteUint16Array(char const *name, uint16_t const *array, uint32_t length);
	virtual void WriteSint32Array(char const *name, int32_t const *array, uint32_t length);
	virtual void WriteUint32Array(char const *name, uint32_t const *array, uint32_t length);
	virtual void WriteFloat32Array(char const *name, float const *array, uint32_t length);
	virtual void WriteFloat64Array(char const *name, double const *array, uint32_t length);
	virtual void WriteString(char const *name, cIGZString const *str);
	virtual void WriteString(char const *name, char const *str);
	virtual void WriteObject(char const *name, cIGZPersistSerializable2 const *obj);
	virtual void WriteObjectRef(char const *name, cIGZPersistSerializableReferent const *obj);
	virtual void WriteObjectRef(char const *name, cIGZUnknown const *obj);
	virtual void WriteTypeInfo(cGZPersistTypeInfo const &info);
	virtual cIGZOStream *OutputStream();

	virtual void Reserved29();
	virtual cIGZPersistResource2 *Resource();
	virtual uint32_t NumDependentResources();
	virtual cIGZPersistResource2 *DependentResource(uint32_t index);
	virtual uint32_t IndexOfObjectRef(cIGZPersistSerializableReferent const *obj);
	virtual uint32_t NumObjectRefs();
	virtual cIGZPersistSerializableReferent *ObjectRef(uint32_t index);
	virtual uint32_t IndexOfDependentResource(cIGZPersistResource2 *resource);

protected:
	int32_t refCount;                                                                  // +0x04
	cRZAutoRefCount<cIGZOStream> stream;                                               // +0x08
	cRZAutoRefCount<cIGZPersistResource2> resource;                                    // +0x0C
	std::vector<cRZAutoRefCount<cIGZPersistResource2> > dependentResources;            // +0x10
	std::map<cIGZPersistResource2 *, uint32_t> dependentResourceIndex;                 // +0x1C
	std::vector<cRZAutoRefCount<cIGZPersistSerializableReferent> > objectRefs;         // +0x28
	std::map<cIGZPersistSerializableReferent *, uint32_t> objectRefIndex;              // +0x34
};

#pragma code_seg(".text$009811A0")
uint32_t cGZPersistSurveyorWriter::Release()
{
	if (--refCount == 0)
	{
		delete this;
		return 0;
	}
	return refCount;
}

#pragma code_seg(".text$009811B5")
void cGZPersistSurveyorWriter::WriteObject(char const *name, cIGZPersistSerializable2 const *obj)
{
	if (obj)
		obj->WriteTo(this);
}

#pragma code_seg(".text$00981205")
uint32_t cGZPersistSurveyorWriter::NumDependentResources()
{
	return dependentResources.size();
}

#pragma code_seg(".text$0098120F")
uint32_t cGZPersistSurveyorWriter::NumObjectRefs()
{
	return objectRefs.size();
}

#pragma code_seg(".text$0098131E")
cIGZPersistResource2 *cGZPersistSurveyorWriter::DependentResource(uint32_t index)
{
	return dependentResources[index];
}

#pragma code_seg(".text$0098132B")
cIGZPersistSerializableReferent *cGZPersistSurveyorWriter::ObjectRef(uint32_t index)
{
	return objectRefs[index];
}

#pragma code_seg()
