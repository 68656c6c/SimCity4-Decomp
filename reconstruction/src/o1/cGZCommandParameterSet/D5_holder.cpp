// flags: o1
// MATCH 0092A5ED: orig 215 B, ours 215 B; byte-identical
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"

// string temporary whose destructor drops the vptr store (ctor 0x00408480)
struct sStrCD5 { virtual void V0(); std::string s; uint32_t rc; sStrCD5(const char *p); };

void *RbIncrement(void *node);   // 0x0040D4C0

struct cTextObjD5
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual void v4();
	virtual void v5();
	virtual void v6();
	virtual void v7();
	virtual void v8();
	virtual void v9();
	virtual void v10();
	virtual void v11();
	virtual void v12();
	virtual void v13();
	virtual void v14();
	virtual void v15();
	virtual void v16();
	virtual void v17();
	virtual void v18();
	virtual void v19();
	virtual void v20();
	virtual void v21();
	virtual void v22();
	virtual void v23();
	virtual void v24();
	virtual void v25();
	virtual void v26();
	virtual void v27();
	virtual void v28();
	virtual void v29();
	virtual void v30();
	virtual void v31();
	virtual void v32();
	virtual void v33();
	virtual void v34();
	virtual void v35();
	virtual void v36();
	virtual void v37();
	virtual void v38();
	virtual void v39();
	virtual void v40();
	virtual void v41();
	virtual void v42();
	virtual void v43();
	virtual void v44();
	virtual void v45();
	virtual void v46();
	virtual void v47();
	virtual void v48();
	virtual void v49();
	virtual void v50();
	virtual void v51();
	virtual void v52();
	virtual void v53();
	virtual void v54();
	virtual bool GetText(cRZString *out);
};

struct cHolderD5
{
	virtual void h0(); virtual void h1(); virtual void h2(); virtual void h3(); virtual void h4(); virtual void h5();
	virtual cTextObjD5 *GetObject(int id);   // 6
	virtual void h7(); virtual void h8(); virtual void h9(); virtual void h10();
	virtual bool MatchKey(uint32_t key, const char *needle, bool caseSens);   // 11
	char pad_0xad[4];
	char *map;   // +8 (tree header)
	bool MatchText(int id, const char *needle, bool caseSens);
};

#pragma code_seg(".text$0092A5ED")
bool cHolderD5::MatchText(int id, const char *needle, bool caseSens)
{
	if (id == -2)
	{
		char *head = map;
		char *n = *(char **)(head + 8);
		for (; n != head; n = (char *)RbIncrement(n))
		{
			uint32_t key = *(uint32_t *)(n + 0x10);
			if (MatchKey(key, needle, caseSens))
				return true;
		}
		return false;
	}
	cTextObjD5 *obj = GetObject(id);
	if (obj != 0)
	{
		cRZString s;
		if (obj->GetText(&s))
		{
			bool r;
			if (s.Find(needle, 0, caseSens) != (uint32_t)-1 && s.size() == strlen(needle))
				r = true;
			else
				r = false;
			return r;
		}
	}
	return false;
}

struct SvcAD5 { virtual void a0(); virtual void a1(); virtual void a2(); };
struct SvcBD5 { virtual void b0(); virtual void b1(); };
struct SysSvcD5 : public SvcAD5, public SvcBD5
{
	SysSvcD5(uint32_t iid, int n);   // 0x0091DE0F
	char d[0x14];
};
struct IfD5 { virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3(); virtual void i4(); };
struct cCellMapD5 { void Init(); uint32_t d[3]; };   // 0x009A9C16
struct cUIntSetD5 { void Init(); uint32_t d[3]; };   // 0x008775E4

struct cSparseSvcD5 : public IfD5, public SysSvcD5
{
	cSparseSvcD5();
	virtual void i0();
	uint32_t f20;
	cCellMapD5 cells;      // +0x24
	uint32_t f30, f34, f38;
	cUIntSetD5 set3c;
	bool b48;
};

#pragma code_seg()
