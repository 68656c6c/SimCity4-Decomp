#ifndef SC4_CGZDBSDFRECORD_H
#define SC4_CGZDBSDFRECORD_H
// cGZDBSDFRecord, from src/o1/cGZDBSDFRecord/DB97f_filerd.cpp
// The class name is the original one (Mac build; vtable 0x00AD9270). The names of the members are ours unless a remark says otherwise.

#include "gzcom.h"
#include "cGZPersistDBSerialRecord.h"
#include "cRZFile.h"
#include "f104RdIface.h"

struct cGZPersistResourceKey;
class cIGZPersistDBRecord;
class cIGZPersistDBSegment;
class cIGZString;

// methods shared with the record interfaces carry their names
class cGZDBSDFRecord : public f104RdIface, public cGZPersistDBSerialRecord
{
public:
	cGZDBSDFRecord(cIGZPersistDBSegment *segment);   // 0x00979985
	virtual ~cGZDBSDFRecord();                        // 0x00979761

	virtual bool QueryInterface(uint32_t iid, void **outPtr);   // 0x0097948A
	virtual uint32_t AddRef();                                   // 0x009794AC
	virtual uint32_t Release();                                  // 0x009794B4
	virtual uint32_t GetSize();                                  // 0x0097954B
	virtual bool GetFieldVoid(void *data, uint32_t length);      // 0x0097956F
	virtual bool SetFieldVoid(const void *data, uint32_t length);   // 0x0097959A
	virtual uint32_t V06(uint32_t a, uint32_t b);                // 0x009795CC
	virtual uint32_t V07(uint32_t a, uint32_t b);                // 0x009795FE
	virtual bool Tell(uint32_t *out);                            // 0x00979698
	virtual bool Seek(uint32_t a, uint32_t b);                   // 0x009796BC
	virtual void Flush();                                        // 0x00979630
	virtual bool GetPath(cIGZString **out);                                      // 0x0097A558
	virtual bool GetName(cIGZString **out);                                      // 0x0097A59C
	virtual bool GetExtension(cIGZString **out);                                 // 0x0097A616
	virtual bool V14(const cGZPersistResourceKey *loc, const cIGZString *path, int mode);   // Open 0x0097A435
	virtual bool V15();                                          // 0x009794BC
	virtual bool V16();                                          // 0x009794FD

	virtual bool SetSize(uint32_t size);                         // 0x0093878E (stub)
	virtual cIGZPersistDBRecord *AsIGZPersistDBRecord();         // 0x009797CA
	virtual bool GetRZCharStr(char *buffer, uint32_t size);      // 0x0093877E (stub)
	virtual uint32_t GetPosition();                              // 0x0097955D (this = +4)
	virtual bool SeekAbsolute(uint32_t position);                // 0x00979648
	virtual bool SeekRelative(int32_t offset);                   // 0x00979670

protected:
	bool isOpen;         // +0x44
	cRZFile reader;     // +0x48
	cRZFile temp;       // +0xC8
	uint32_t state;      // +0x148
};

#endif
