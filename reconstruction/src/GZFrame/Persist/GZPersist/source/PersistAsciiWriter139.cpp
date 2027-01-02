// flags: o1
// cGZPersistASCIIWriter (clsid 0x3B0AB2B4, vtable 0x00ADA288): writes
// serialized resources as indented text, for debugging. Same layout as the
// binary writer: reference count at +4 and the stack of surveyor writers at
// +8, whose top supplies the (text) output stream. Methods that are identical
// to the binary writer's (QueryInterface, AddRef, Release, the IGZUnknown
// WriteObjectRef overload, OutputStream) are folded with them by the linker
// and only declared here. Names marked (inferred) come from evidence.
#include <deque>
#include <stddef.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cIGZCOM.h"
#include "cIGZOStream.h"
#include "cIGZPersistResource.h"
#include "cGZPersistResourceKey.h"
#include "cIGZPersistSurveyorWriter.h"
#include "cGZPersistASCIIWriter.h"

class cIGZPersistResource2;

class cIGZPersistSerializableReferent;

cIGZCOM *GZCOM();   // 0x0090DDF1

template class std::deque<cRZAutoRefCount<cIGZPersistSurveyorWriter> >;

__forceinline void PutResource(cIGZOStream *s, cIGZString *name)
{
	s->SetRZCharStr("Resource ");
	s->SetGZStr(*name);
	s->SetRZCharStr(" ");
}

__forceinline void PutDep(cIGZOStream *s, uint32_t i, cIGZString *name)
{
	s->SetRZCharStr("   Dep. Resource #");
	s->SetUint32(i);
	s->SetRZCharStr(" ");
	s->SetGZStr(*name);
	s->SetRZCharStr(" ");
}

__forceinline void PutObject(cIGZOStream *s, uint32_t i, cIGZString *name)
{
	s->SetRZCharStr("   Object #");
	s->SetUint32(i);
	s->SetRZCharStr(" ");
	s->SetGZStr(*name);
	s->SetRZCharStr("\n");
}

__forceinline void PutExtRef(cIGZOStream *s, cIGZString *name, cIGZPersistSerializableReferent const *obj,
	cIGZPersistResource2 *res, cIGZPersistSurveyorWriter *sv)
{
	s->SetRZCharStr("Object ID ");
	uint32_t objIndex = res->IndexOfObject(obj);
	s->SetUint32(objIndex);
	s->SetRZCharStr(" ");
	s->SetGZStr(*name);
	s->SetRZCharStr(" in dep. resource #");
	uint32_t depIndex = sv->IndexOfDependentResource(res);
	s->SetUint32(depIndex);
	s->SetRZCharStr(" ");
}

__forceinline void PutLocalRef(cIGZOStream *s, cIGZString *name, cIGZPersistSerializableReferent const *obj,
	cIGZPersistSurveyorWriter *sv)
{
	s->SetRZCharStr("Object #");
	uint32_t refIndex = sv->IndexOfObjectRef(obj);
	s->SetUint32(refIndex);
	s->SetRZCharStr(" ");
	s->SetGZStr(*name);
}

#pragma code_seg(".text$00982F2B")
void cGZPersistASCIIWriter::WriteObjectRef(char const *name, cIGZPersistSerializableReferent const *obj)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      cIGZPersistSerializableReferent* ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	if (obj)
	{
		cIGZPersistResource2 *res = obj->Resource();
		if (surveyors.back()->Resource() != res)
		{
			PutExtRef(OutputStream(), const_cast<cIGZPersistSerializableReferent *>(obj)->TypeInfo().name, obj, res, surveyors.back());
			WriteKey(res->Resource()->GetKey());
		}
		else
		{
			PutLocalRef(OutputStream(), const_cast<cIGZPersistSerializableReferent *>(obj)->TypeInfo().name, obj, surveyors.back());
			OutputStream()->SetRZCharStr(" GZCLSID: ");
			WriteUint32InHex(const_cast<cIGZPersistSerializableReferent *>(obj)->TypeInfo().clsid);
		}
	}
	else
		OutputStream()->SetRZCharStr("0");
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$009835ED")
void cGZPersistASCIIWriter::WriteRoot(cIGZPersistResource2 const *resource, cIGZOStream *stream)
{
	cRZAutoRefCount<cIGZPersistSurveyorWriter> surveyor;
	GZCOM()->GetClassObject(0xBB194C78, 0x9B194C66, reinterpret_cast<void **>(surveyor.AsPPObj()));
	surveyors.push_back(surveyor);
	surveyors.back()->WriteRoot(resource, stream);
	PutResource(OutputStream(), const_cast<cIGZPersistResource2 *>(resource)->TypeInfo().name);
	WriteKey(const_cast<cIGZPersistResource2 *>(resource)->KeyHolder()->GetKey());
	OutputStream()->SetRZCharStr("\n");
	for (uint32_t i = 0; i < surveyors.back()->NumObjectRefs(); i++)
	{
		cIGZPersistSerializableReferent *ref = surveyors.back()->ObjectRef(i);
		PutDep(OutputStream(), i, ref->TypeInfo().name);
		WriteKey(ref->KeyHolder()->GetKey());
		OutputStream()->SetRZCharStr("\n");
	}
	for (uint32_t i = 0; i < surveyors.back()->NumDependentResources(); i++)
		PutObject(OutputStream(), i, surveyors.back()->DependentResource(i)->TypeInfo().name);
	OutputStream()->SetRZCharStr("\n");
	for (uint32_t i = 0; i < surveyors.back()->NumDependentResources(); i++)
	{
		cIGZPersistResource2 *dep = surveyors.back()->DependentResource(i);
		PutObject(OutputStream(), i, dep->TypeInfo().name);
		OutputStream()->SetRZCharStr("   {\n");
		dep->WriteTo(this);
		OutputStream()->SetRZCharStr("   }\n\n");
	}
	OutputStream()->SetRZCharStr("\n");
	OutputStream()->Flush();
	for (uint32_t i = 0; i < surveyors.back()->NumObjectRefs(); i++)
		surveyors.back()->ObjectRef(i)->Slot10();
	surveyors.pop_back();
}

#pragma code_seg()

// the scalar deleting destructor (compiler-generated in the original; the
// destructor itself is out of line)
struct AscWriterDel139 { void *Delete(uint32_t flags); };

#pragma code_seg(".text$0098332D")
void *AscWriterDel139::Delete(uint32_t flags)
{
	cGZPersistASCIIWriter *w = (cGZPersistASCIIWriter *)this;
	w->cGZPersistASCIIWriter::~cGZPersistASCIIWriter();
	if (flags & 1)
		operator delete(w);
	return w;
}
#pragma code_seg()
