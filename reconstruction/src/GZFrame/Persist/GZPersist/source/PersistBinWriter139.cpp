// flags: o1
// cGZPersistBinaryWriter (clsid 0xBB100367, vtable 0x00ADA210): writes
// serialized resources to a binary stream. As with the reader, every write
// takes a leading argument it does not use (presumably the field name the
// ASCII writer prints). Output goes to the stream of the writer on top of a
// stack of surveyor writers (cGZPersistSurveyorWriter, clsid 0xBB194C78, which
// WriteRoot() creates through COM and runs first to collect the objects and
// dependent resources). Names marked (inferred) come from evidence, not symbols.
#include <deque>
#include <stddef.h>
#include "gzcom.h"
#include "cIGZString.h"
#include "cGZPersistResourceKey.h"
#include "cIGZCOM.h"
#include "cIGZOStream.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistSurveyorWriter.h"
#include "cGZPersistBinaryWriter.h"

cIGZCOM *GZCOM();   // 0x0090DDF1

template class std::deque<cRZAutoRefCount<cIGZPersistSurveyorWriter> >;

inline void PutUint32(cIGZOStream *s, uint32_t v)
{
	s->SetUint32(v);
}

#pragma code_seg(".text$009833CC")
void cGZPersistBinaryWriter::WriteRoot(cIGZPersistResource2 const *resource, cIGZOStream *stream)
{
	cRZAutoRefCount<cIGZPersistSurveyorWriter> surveyor;
	GZCOM()->GetClassObject(0xBB194C78, 0x9B194C66, reinterpret_cast<void **>(surveyor.AsPPObj()));
	surveyors.push_back(surveyor);
	surveyors.back()->WriteRoot(resource, stream);
	uint32_t count = surveyors.back()->NumObjectRefs();
	OutputStream()->SetUint32(count);
	for (uint32_t i = 0; i < surveyors.back()->NumObjectRefs(); i++)
	{
		cIGZPersistSerializableReferent *ref = surveyors.back()->ObjectRef(i);
		cIGZPersistResource *a = ref->KeyHolder();
		cIGZPersistResource *b = ref->KeyHolder();
		cIGZPersistResource *c = ref->KeyHolder();
		uint32_t type = a->GetKey().type;
		uint32_t instance = b->GetKey().instance;
		uint32_t group = c->GetKey().group;
		cIGZOStream *s = OutputStream();
		s->SetUint32(group);
		s->SetUint32(instance);
		s->SetUint32(type);
	}
	count = surveyors.back()->NumDependentResources();
	OutputStream()->SetUint32(count);
	for (uint32_t i = 0; i < surveyors.back()->NumDependentResources(); i++)
		PutUint32(OutputStream(), surveyors.back()->DependentResource(i)->TypeInfo().clsid);
	for (uint32_t i = 0; i < surveyors.back()->NumDependentResources(); i++)
		surveyors.back()->DependentResource(i)->WriteTo(this);
	OutputStream()->Flush();
	for (uint32_t i = 0; i < surveyors.back()->NumObjectRefs(); i++)
		surveyors.back()->ObjectRef(i)->Slot10();
	surveyors.pop_back();
}

#pragma code_seg()

// the scalar deleting destructor (compiler-generated in the original; the
// destructor itself is out of line)
struct BinWriterDel139 { void *Delete(uint32_t flags); };

#pragma code_seg(".text$009832F8")
void *BinWriterDel139::Delete(uint32_t flags)
{
	cGZPersistBinaryWriter *w = (cGZPersistBinaryWriter *)this;
	w->cGZPersistBinaryWriter::~cGZPersistBinaryWriter();
	if (flags & 1)
		operator delete(w);
	return w;
}
#pragma code_seg()
