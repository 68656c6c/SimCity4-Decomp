// flags: o1
// Registration of a named entry (0x92B075), names inferred.
#include <string>
#include "gzcom.h"
#include "sNodeF83.h"

void __cdecl RZSTLFree(void *p);   // 0x0090CF63
struct StrNVF83
{
	void *vt;
	char *start;
	char unknown_0x08[0xC];
	StrNVF83(const char *s);   // 0x00408480
	StrNVF83 &operator=(const StrNVF83 &o);   // 0x00424380
	~StrNVF83() { if (start) RZSTLFree(start); }
};
struct StrF83 { StrF83(); ~StrF83(); char d[0x14]; };   // 0x00578390, 0x00414250
struct cTwoStrF83
{
	unsigned f0;
	StrF83 a, b;
};
struct PairF83
{
	unsigned first;
	cTwoStrF83 second;
	PairF83(const unsigned &k, const cTwoStrF83 &v);   // 0x0092ACCA
};
struct ResF83 { sNodeF83 *it; bool inserted; };
struct TreeHF83
{
	sNodeF83 *header;
	unsigned count;
	unsigned char cmp;
	sNodeF83 *Find(const unsigned &k);       // 0x0098129C
	ResF83 Insert(const PairF83 &v);         // 0x0092AFF1
};
struct sEntF83 { unsigned id; char b[0x14]; char c[1]; };

struct cRegF83 {
    virtual void vfn_0x00() = 0; virtual void vfn_0x04() = 0; virtual void vfn_0x08() = 0; virtual void vfn_0x0c() = 0;
    virtual void vfn_0x10() = 0; virtual void vfn_0x14() = 0; virtual void vfn_0x18() = 0; virtual void vfn_0x1c() = 0;
	virtual void Hook(unsigned id, unsigned z) = 0;   // 8
	char pad_0x4[0x24 - 4];
	TreeHF83 t24;
	bool Notify(sEntF83 *a, bool flag, void *c);   // 0x00929E54
	bool RegisterCommand(unsigned id, const char *name, unsigned z);   // 0x0092B075
};
#pragma code_seg(".text$0092B075")
bool cRegF83::RegisterCommand(unsigned id, const char *name, unsigned z)
{
	unsigned key = id;
	if (key && name)
	{
		if (t24.Find(id) == t24.header)
		{
			PairF83 pr(id, cTwoStrF83());
			ResF83 r = t24.Insert(pr);
			sNodeF83 *it = r.it;
			cTwoStrF83 *v = (cTwoStrF83 *)((char *)it + 0x14);
			v->f0 = key;
			{
				StrNVF83 tmp(name);
				*(StrNVF83 *)&v->a = tmp;
			}
			Hook(key, z);
			Notify((sEntF83 *)v, true, 0);
			return true;
		}
	}
	return false;
}
#pragma code_seg()
