// flags: o1
// More small methods of the sound stream family (names inferred).
#include <string.h>
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct cTmpStr
{
	cTmpStr(const char *s);   // 0x00408480
	void *vp;
	std::string str;
	uint32_t refCount;
};

class cStmName
{
public:
	virtual void v0();
	cRZString name4;      // +4 (the real object is larger)
	bool SetName4(const char *s);
};

#pragma code_seg(".text$0096B996")
bool cStmName::SetName4(const char *s)
{
	cTmpStr tmp(s);
	name4 = *(cRZString *)&tmp;
	return true;
}

class cStmName8
{
public:
	virtual void v0();
	uint32_t pad4;
	cRZString name8;      // +8
	bool SetName8(const char *s);
};

#pragma code_seg(".text$0096B9CC")
bool cStmName8::SetName8(const char *s)
{
	cTmpStr tmp(s);
	name8 = *(cRZString *)&tmp;
	return true;
}

class cStmBuf
{
public:
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7();
	virtual void v8();      // +0x20
	uint32_t pad04;
	uint32_t refs;          // +8
	uint8_t pad0c[0x24 - 0xC];
	uint32_t size;          // +0x24
	uint32_t value28;       // +0x28
	uint8_t pad2c[0x44 - 0x2C];
	char *buf;              // +0x44

	void Set04(uint32_t x);
	bool Release44();
	bool Acquire(void **out, uint32_t unused);
	bool Unacquire();
	bool SetValue28(uint32_t v);
	uint8_t flag04;
};

#pragma code_seg(".text$0096BBA1")
bool cStmBuf::Release44()
{
	v8();
	if (refs)
	{
		delete[] buf;
		buf = 0;
		refs = 0;
	}
	return true;
}

#pragma code_seg(".text$0096BBC4")
bool cStmBuf::Acquire(void **out, uint32_t unused)
{
	if (++refs == 1)
	{
		buf = new char[size];
		if (!buf)
			return false;
	}
	*out = buf;
	return true;
}

#pragma code_seg(".text$0096BBF5")
bool cStmBuf::Unacquire()
{
	if (--refs == 0)
	{
		delete[] buf;
		buf = 0;
	}
	return true;
}

#pragma code_seg(".text$0096BC0E")
bool cStmBuf::SetValue28(uint32_t v)
{
	value28 = v;
	return true;
}

class cStmFlag
{
public:
	uint32_t vptr;
	uint32_t value4;
	uint8_t flag8;
	void Set(uint32_t x);
};

#pragma code_seg(".text$0096BA02")
void cStmFlag::Set(uint32_t x)
{
	value4 = x;
	flag8 = 1;
}

#pragma code_seg()
