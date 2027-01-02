// flags: o1
// A sound stream reader of the family behind vtable 0x00AD76D8 (called cStmA
// in SndStream.cpp and cStmC in the f16 files; this file calls it cStmUTM
// after the "UTM0" tag it parses). Constructor, destructor, the resource
// open (slot 7) and the header parse. All names are inferred.
#include <string.h>
#include "gzcom.h"
#include "cIAuxU.h"
#include "cISrcU.h"

template <class T> struct cRefHand
{
	cRefHand() : p(0) {}
	~cRefHand()
	{
		if (p)
			p->Release();
	}
	cRefHand &Assign(T *q);   // 0x005447B0
	void **AsPPVoid();        // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};
template <class T> struct cRefHand2
{
	cRefHand2() : p(0) {}
	~cRefHand2()
	{
		if (p)
			p->Release();
	}
	cRefHand2 &Assign(T *q);   // 0x0094909A
	void **AsPPVoid();         // 0x004F20A0
	T *operator->() const { return p; }
	T *p;
};

void __cdecl UTMDecodeFrame(void *table);   // 0x0096D51B

class cStmUTM
{
public:
	cStmUTM(uint32_t a, uint32_t b, uint32_t c);   // 0x0096C152
	virtual bool QueryInterface(uint32_t iid, void **outPtr);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	virtual bool v3(uint32_t);
	virtual bool v4(uint32_t);
	virtual bool SetKey(const uint32_t *v);
	virtual bool GetKey(uint32_t *v);
	virtual bool v7();
	virtual bool Close();
	virtual bool IsOpen();
	virtual uint32_t GetSize();
	virtual bool Acquire(void **out, uint32_t *size);
	virtual bool Unlock();
	virtual bool IsLocked();
	virtual uint32_t ReadPart(void *dst, uint32_t n);
	virtual bool Forward();
	virtual void *GetName();
	virtual bool DataIsValid();
	virtual bool SetReady(bool b);
	virtual uint32_t v19();
	virtual void v20(uint32_t);
	virtual ~cStmUTM();

	bool Parse();   // 0x0096C1E1
	void CloseRecords();   // 0x0096C0EF

	uint32_t refCount;                   // +4
	uint32_t x08, x0c, x10;
	cRefHand<cISrcU> src;                // +0x14
	cRefHand2<cIAuxU> aux;               // +0x18
	uint8_t blob[0x14];                  // +0x1C
	uint32_t x30;
	char *buf34;                         // +0x34
	int cnt38;                           // +0x38
	char *buf3c;                         // +0x3C
	uint32_t x40, x44, x48;
	bool f4c;
	bool f4d;
	uint32_t x50, x54;
	bool f58;
	uint8_t pad59[3];
	uint8_t table[0xD44];                // +0x5C
};

#pragma code_seg(".text$0096BF08")
uint32_t cStmUTM::ReadPart(void *dst, uint32_t n)
{
	uint32_t total = n;
	bool first = true;
	uint32_t mark;
	if (!f58)
	{
		try
		{
			uint16_t *p = (uint16_t *)dst;
			while (n)
			{
				UTMDecodeFrame(table);
				for (uint32_t i = 0; i < 0x1b0; i++)
				{
					uint32_t v = ((uint32_t *)this)[0x1b8 + i] & 0x1ffff;
					if (v > 0x7fff && v < 0x18000)
					{
						f58 = true;
						if (first)
						{
							first = false;
							mark = x48 - n + total;
						}
						v = 0;
					}
					*p++ = (uint16_t)v;
					n -= 2;
					if (n == 0)
						break;
					if (f58)
						goto done;
				}
				if (f58)
					goto done;
			}
		}
		catch (...)
		{
			f58 = true;
		}
	}
done:
	if (f58)
		memset(dst, 0, total);
	x48 += n;
	return total - n;
}

#pragma code_seg()
