// flags: o1
// A sound stream reader of the family behind vtable 0x00AD76D8 (called cStmA
// in SndStream.cpp and cStmC in the f16 files; this file calls it cStmUTM_0096C152
// after the "UTM0" tag it parses). Constructor, destructor, the resource
// open (slot 7) and the header parse. All names are inferred.
#include <string.h>
#include "gzcom.h"
#include "cIAuxU.h"
#include "cISrcU.h"
#include "cGZPersistResourceKey.h"

template <class T> struct cRefHand_0096C152
{
	cRefHand_0096C152() : p(0) {}
	~cRefHand_0096C152()
	{
		if (p)
			p->Release();
	}
	cRefHand_0096C152 &Assign(T *q);   // 0x005447B0
	void **AsPPVoid();        // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};
template <class T> struct cRefHand2_0096C152
{
	cRefHand2_0096C152() : p(0) {}
	~cRefHand2_0096C152()
	{
		if (p)
			p->Release();
	}
	cRefHand2_0096C152 &Assign(T *q);   // 0x0094909A
	void **AsPPVoid();         // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};

void __cdecl RZMemSet_0096C152(void *dst, uint8_t value, uint32_t size);   // 0x0090FFB1

class cStmUTM_0096C152
{
public:
	cStmUTM_0096C152(uint32_t a, uint32_t b, uint32_t c);   // 0x0096C152
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool v3(uint32_t);
	virtual bool v4(uint32_t);
	virtual bool SetTriple_0096C152(const uint32_t *v);
	virtual bool GetTriple_0096C152(uint32_t *v);
	virtual bool v7_0096C152();
	virtual bool Free();
	virtual bool HasBuffer_0096C152();
	virtual uint32_t GetSize_0096C152();
	virtual bool Acquire(void **out, uint32_t *size);
	virtual bool Unlock();
	virtual bool IsLocked();
	virtual uint32_t Read(void *dst, uint32_t n);
	virtual bool Forward();
	virtual void *GetName_0096C152();
	virtual bool Ready_0096C152();
	virtual bool SetReady_0096C152(bool b);
	virtual uint32_t v19_0096C152();
	virtual void v20_0096C152(uint32_t);
	virtual ~cStmUTM_0096C152();

	bool Parse_0096C152();   // 0x0096C1E1
	void Reset();   // 0x0096C0EF

	uint32_t refCount;                   // +4
	cGZPersistResourceKey key;            // +0x08
	cRefHand_0096C152<cISrcU> src;                // +0x14
	cRefHand2_0096C152<cIAuxU> aux;               // +0x18
	uint8_t blob[0x14];                  // +0x1C
	uint32_t x30;
	char *buf34_0096C152;                         // +0x34
	int cnt38_0096C152;                           // +0x38
	char *buf3c_0096C152;                         // +0x3C
	uint32_t x40, x44, x48;
	bool f4c_0096C152;
	bool f4d_0096C152;
	uint32_t x50, x54;
	bool f58;
	uint8_t pad59[3];
	uint8_t table[0xD44];                // +0x5C
};

#pragma code_seg(".text$0096C152")
cStmUTM_0096C152::cStmUTM_0096C152(uint32_t a, uint32_t b, uint32_t c)
    : refCount(0), key(a, b, c), x30(0), buf34_0096C152(0), cnt38_0096C152(0), buf3c_0096C152(0), x40(0), x44(0), x48(0),
      f4c_0096C152(false), f4d_0096C152(false), x50(0), x54(0), f58(false)
{
	RZMemSet_0096C152(blob, 0, sizeof(blob));
	RZMemSet_0096C152(table, 0, sizeof(table));
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
