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
#include "cGZPersistResourceKey.h"
#include "cRZAutoRefCount.h"
#include "cIGZOStream.h"
#include "cIGZPersistResource.h"
#include "cIGZPersistResource2.h"
#include "cIGZPersistSerializableReferent.h"
#include "cIGZPersistSurveyorWriter.h"

class cIGZVariant;

// cIGZOStream's float and double setters are called through these free
// functions (operator<<-style, returning the stream).
cIGZOStream &WriteFloatToStream(cIGZOStream &stream, float value);    // 0x0040CEF0
cIGZOStream &WriteDoubleToStream(cIGZOStream &stream, double value);  // 0x004A7560

// The stack of surveyors is a deque whose constructor (0x0089223D) and
// destructor (0x00983105) the original did not inline.
struct cSurveyorStack : public std::deque<cRZAutoRefCount<cIGZPersistSurveyorWriter> >
{
	cSurveyorStack();
	~cSurveyorStack();
};

class cGZPersistASCIIWriter : public cIGZPersistWriter
{
public:
	cGZPersistASCIIWriter();
	virtual ~cGZPersistASCIIWriter() {}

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

	void WriteUint32InHex(uint32_t value);
	void WriteKey(cGZPersistResourceKey const &key);

protected:
	int32_t refCount;                                                    // +0x04
	cSurveyorStack surveyors;          // +0x08
};

extern "C" int __cdecl sprintf(char *buffer, const char *format, ...);   // 0x009F06B2

#pragma code_seg(".text$00983314")
cGZPersistASCIIWriter::cGZPersistASCIIWriter() :
	refCount(0)
{
}

#pragma code_seg(".text$00982048")
void cGZPersistASCIIWriter::WriteBool(char const *name, bool value)
{
	char const *text = value ? "true" : "false";
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      bool ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetRZCharStr(text);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$0098209E")
void cGZPersistASCIIWriter::WriteSint8(char const *name, int8_t value)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Sint8 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetSint8(value);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$009820E4")
void cGZPersistASCIIWriter::WriteUint8(char const *name, uint8_t value)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Uint8 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetUint8(value);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$0098212A")
void cGZPersistASCIIWriter::WriteSint16(char const *name, int16_t value)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Sint16 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetSint16(value);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$00982170")
void cGZPersistASCIIWriter::WriteUint16(char const *name, uint16_t value)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Uint16 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetUint16(value);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$009821B6")
void cGZPersistASCIIWriter::WriteSint32(char const *name, int32_t value)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Sint32 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetSint32(value);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$009821FC")
void cGZPersistASCIIWriter::WriteUint32(char const *name, uint32_t value)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Uint32 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetUint32(value);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$00982242")
void cGZPersistASCIIWriter::WriteFloat32(char const *name, float value)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Float32 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	WriteFloatToStream(*s, value).SetRZCharStr("\n");
}

#pragma code_seg(".text$0098228D")
void cGZPersistASCIIWriter::WriteFloat64(char const *name, double value)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Float64 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	WriteDoubleToStream(*s, value).SetRZCharStr("\n");
}

#pragma code_seg(".text$009822DA")
void cGZPersistASCIIWriter::WriteBoolArray(char const *name, bool const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      bool ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		bool b = *(array++);
		char const *text = b ? "true" : "false";
		s = OutputStream();
		s->SetRZCharStr(text);
		s->SetRZCharStr(", ");
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$0098237B")
void cGZPersistASCIIWriter::WriteSint8Array(char const *name, int8_t const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Sint8 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		int8_t v = *array;
		s = OutputStream();
		s->SetSint8(v);
		s->SetRZCharStr(", ");
		array++;
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$00982411")
void cGZPersistASCIIWriter::WriteUint8Array(char const *name, uint8_t const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Uint8 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		uint8_t v = *array;
		s = OutputStream();
		s->SetUint8(v);
		s->SetRZCharStr(", ");
		array++;
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$009824A7")
void cGZPersistASCIIWriter::WriteSint16Array(char const *name, int16_t const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Sint16 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		int16_t v = *array;
		s = OutputStream();
		s->SetSint16(v);
		s->SetRZCharStr(", ");
		array++;
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$0098253C")
void cGZPersistASCIIWriter::WriteUint16Array(char const *name, uint16_t const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Uint16 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		uint16_t v = *array;
		s = OutputStream();
		s->SetUint16(v);
		s->SetRZCharStr(", ");
		array++;
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$009825D1")
void cGZPersistASCIIWriter::WriteSint32Array(char const *name, int32_t const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Sint32 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		int32_t v = *array;
		s = OutputStream();
		s->SetSint32(v);
		s->SetRZCharStr(", ");
		array++;
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$00982665")
void cGZPersistASCIIWriter::WriteUint32Array(char const *name, uint32_t const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Uint32 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		uint32_t v = *array;
		s = OutputStream();
		s->SetUint32(v);
		s->SetRZCharStr(", ");
		array++;
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$009826F9")
void cGZPersistASCIIWriter::WriteFloat32Array(char const *name, float const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Float32 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		float v = *array;
		WriteFloatToStream(*OutputStream(), v).SetRZCharStr(", ");
		array++;
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$00982788")
void cGZPersistASCIIWriter::WriteFloat64Array(char const *name, double const *array, uint32_t length)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      Float64 ");
	s->SetRZCharStr(name);
	s->SetRZCharStr("[");
	s->SetUint32(length);
	s->SetRZCharStr("] = ");
	for (uint32_t i = 0; i < length; i++)
	{
		double v = *array;
		WriteDoubleToStream(*OutputStream(), v).SetRZCharStr(", ");
		array++;
	}
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$00982819")
void cGZPersistASCIIWriter::WriteString(char const *name, cIGZString const *str)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      RZString ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetGZStr(*str);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$0098285F")
void cGZPersistASCIIWriter::WriteString(char const *name, char const *str)
{
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      RZChar* ");
	s->SetRZCharStr(name);
	s->SetRZCharStr(" = ");
	s->SetRZCharStr(str);
	s->SetRZCharStr("\n");
}

#pragma code_seg(".text$009828A5")
void cGZPersistASCIIWriter::WriteUint32InHex(uint32_t value)
{
	char buffer[11] = "0x00000000";
	sprintf(buffer, "0x%08x", value);
	OutputStream()->SetRZCharStr(buffer);
}

#pragma code_seg(".text$009828EA")
void cGZPersistASCIIWriter::WriteKey(cGZPersistResourceKey const &key)
{
	OutputStream()->SetRZCharStr("G:");
	WriteUint32InHex(key.group);
	OutputStream()->SetRZCharStr(" I:");
	WriteUint32InHex(key.instance);
	OutputStream()->SetRZCharStr(" T:");
	WriteUint32InHex(key.type);
}

#pragma code_seg(".text$0098298A")
void cGZPersistASCIIWriter::WriteObject(char const *name, cIGZPersistSerializable2 const *obj)
{
	OutputStream()->SetRZCharStr("      Object GZCLSID: ");
	if (obj)
	{
		WriteUint32InHex(obj->TypeInfo().clsid);
		OutputStream()->SetRZCharStr("\n      {\n");
		obj->WriteTo(this);
		OutputStream()->SetRZCharStr("      }\n");
	}
	else
		WriteUint32InHex(0);
	OutputStream()->SetRZCharStr("\n");
}

#pragma code_seg(".text$00982A1F")
void cGZPersistASCIIWriter::WriteTypeInfo(cGZPersistTypeInfo const &info)
{
	cIGZString *typeName = info.name;
	cIGZOStream *s = OutputStream();
	s->SetRZCharStr("      TypeName: ");
	s->SetGZStr(*typeName);
	s->SetRZCharStr(" GZCLSID: ");
	WriteUint32InHex(info.clsid);
	s = OutputStream();
	s->SetRZCharStr(" Version: ");
	s->SetUint32(info.data);
	s->SetRZCharStr("\n");
}

#pragma code_seg()
