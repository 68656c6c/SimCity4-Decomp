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
#include "cRZAutoRefCount.h"
#include "cIGZOStream.h"
#include "cIGZPersistSerializableReferent.h"
#include "cIGZPersistSurveyorWriter.h"

class cIGZPersistResource2;

// The stack of surveyors is a deque whose constructor (0x0089223D) and
// destructor (0x00983105) the original did not inline.
struct cSurveyorStack : public std::deque<cRZAutoRefCount<cIGZPersistSurveyorWriter> >
{
	cSurveyorStack();
	~cSurveyorStack();
};

class cGZPersistBinaryWriter : public cIGZPersistWriter
{
public:
	cGZPersistBinaryWriter();
	virtual ~cGZPersistBinaryWriter();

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

protected:
	int32_t refCount;                                       // +0x04
	cSurveyorStack surveyors;          // +0x08
};

template class std::deque<cRZAutoRefCount<cIGZPersistSurveyorWriter> >;

#pragma code_seg()

#pragma code_seg(".text$00983291")
cGZPersistBinaryWriter::~cGZPersistBinaryWriter()
{
}

#pragma code_seg()
// @place 00982B23 ?_M_pop_back_aux@?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@IAEXXZ
// @place 00982B93 ??$__destroy_aux@U?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@0@0ABU__false_type@0@@Z
// @place 00982BD7 ?pop_back@?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@QAEXXZ
// @place 00982D19 ??$__destroy@U?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@YAXU?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@0@0PAV?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@Z
// @place 00983133 ?_M_push_back_aux_v@?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@IAEXABV?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@Z
// @place 00982D46 ??$_Destroy@U?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@@_STL@@YAXU?$_Deque_iterator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@U?$_Nonconst_traits@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@0@0@Z
// @place 00983105 ??1?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@QAE@XZ
// @place 009832AD ?push_back@?$deque@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@V?$allocator@V?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@_STL@@@_STL@@QAEXABV?$cRZAutoRefCount@VcIGZPersistSurveyorWriter@@@@@Z
