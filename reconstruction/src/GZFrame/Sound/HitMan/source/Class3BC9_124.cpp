// flags: o1
// cClass3BC9 (director class 0x3BC9E6E0, constructor 0x0093A280): Slot5 (find an
// entry by name in the list at +0x24) and Slot10 (read a text file line by
// line). Names inferred.
#include <stdio.h>
#include <string.h>
#include <string>
#include <new>
#include "gzcom.h"
#include "gzcom.h"
#include "cRZString.h"

struct LNode { LNode *next; LNode *prev; void *value; };
struct cSegCtor { cSegCtor(cIGZString *name, uint32_t a, uint32_t b); char d[0x20]; };   // 0x0093A42E
struct cLB { LNode *head; void Remove(cSegCtor *const &v); };   // 0x009D74D9

class cIEntry { public:
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
    virtual void vfn_0x20() = 0; virtual void vfn_0x24() = 0;
	virtual bool Match(cIEntry *self, bool flag) = 0;   // +0x28
};
struct cEntryObj { void *Find(uint32_t id); };   // 0x0093A1A1

void __cdecl RZSTLFree(void *);   // 0x0090CF63
struct sNameTmp
{
	void *vp;
	char *p;
	uint32_t pad[3];
	void Ctor(const void *name);   // 0x0040AE00
};

class cC3BC
{
public:
	virtual void v0();
	uint8_t pad[0x20];
	cLB list24;
	cSegCtor *f28;
	void Slot4(cIGZString *name, uint32_t a, cSegCtor *e);   // 0x0093A498
	bool Slot5(cIGZString *name, uint32_t x, uint32_t *out);   // 0x0093A323
	bool Slot10(const void *name);   // 0x0093A395
};

#pragma code_seg(".text$0093A323")
bool cC3BC::Slot5(cIGZString *name, uint32_t x, uint32_t *out)
{
	for (LNode *n = list24.head->next; n != list24.head; n = n->next)
	{
		cIEntry *e = (cIEntry *)n->value;
		if (e->Match(e, true))
		{
			void *r = ((cEntryObj *)n->value)->Find(x);
			if (r)
			{
				*out = (uint32_t)r;
				return true;
			}
		}
	}
	cRZString tmp;
	tmp.Copy(*name);
	return false;
}

#pragma code_seg(".text$0093A395")
bool cC3BC::Slot10(const void *name)
{
	sNameTmp tmp;
	tmp.Ctor(name);
	char *s = tmp.p;
	FILE *f = fopen(s, "rt");
	if (!f)
	{
		if (s)
			RZSTLFree(s);
		return false;
	}
	char line[0x400];
	char word[0x400];
	int n;
	while (fgets(line, 0x400, f))
		sscanf(line, "%s %ld (", word, &n);
	if (s)
		RZSTLFree(s);
	return true;
}

#pragma code_seg(".text$0093A498")
void cC3BC::Slot4(cIGZString *name, uint32_t a, cSegCtor *e)
{
	e = new cSegCtor(name, a, (uint32_t)e);
	list24.Remove(e);
	cRZString tmp;
	tmp.Copy(*name);
	f28 = e;
}
#pragma code_seg()
