// flags: o1
// cGZRegistry (Mac name; vtable 0x00ACFDAC, svc id 0x25076B9E): a multimap of
// category -> (name, value) strings, plus a small ref-counting proxy (vtable 0x00ACFDCC).
#include <string.h>
#include <map>
#include <string>
#include "cRZString.h"

struct cRZStringLess_0092212C
{
	bool operator()(const cRZString &a, const cRZString &b) const;   // 0x004B5E10
};
typedef std::pair<cRZString, cRZString> tNameValue_0092212C;
typedef std::multimap<cRZString, tNameValue_0092212C, cRZStringLess_0092212C> tRegistryMap_0092212C;
typedef void (__cdecl *tRegistryEnumProc)(cIGZString *name, cIGZString *value, void *userData);

extern std::string gRegSep1_0092212C;   // 0x00B629C4
extern std::string gRegSep2_0092212C;   // 0x00B629D8

class cRegistry78_0092212C
{
public:
	virtual bool QueryInterface(uint32_t iid, void **out);   // 0x00921BB0
	virtual uint32_t AddRef();                               // 0x0093056F
	virtual uint32_t Release();                              // 0x00930577
	virtual bool Register(const cIGZString &spec);           // 0x0092212C
	virtual bool Unregister_0092212C(const cIGZString &spec);         // 0x00921D97
	virtual bool Lookup(const char *category, const cIGZString *name, cIGZString *out);   // 0x00921DD8
	virtual bool MakeRegistryName_0092212C(const char *base, const cIGZString *a, const cIGZString *b, cIGZString *out);   // 0x00921C95
	virtual bool EnumCategory_0092212C(const char *category, tRegistryEnumProc proc, void *userData);   // 0x00921EB2

	uint8_t pad_0x04[0x20 - 4];
	tRegistryMap_0092212C reg;                 // +0x20
	cRegistry78_0092212C *Ctor_0092212C();       // 0x00922088
	void Dtor_0092212C();               // 0x00921F9B
	cRegistry78_0092212C *SDel_0092212C(unsigned flags);   // 0x009220C6
};
#pragma code_seg(".text$0092212C")
bool cRegistry78_0092212C::Register(const cIGZString &spec)
{
	cRZString rest(spec);
	cRZString category;
	cRZString value;
	cRZString name;
	uint32_t pos = rest.find(gRegSep1_0092212C);
	category.append(rest.substr(0, pos));
	rest = rest.substr(pos + gRegSep1_0092212C.size());
	pos = rest.find(gRegSep2_0092212C);
	name = rest.substr(0, pos).c_str();
	rest = rest.substr(pos + gRegSep2_0092212C.size());
	value = rest.substr(0, rest.find(gRegSep2_0092212C)).c_str();
	tNameValue_0092212C entry(name, value);
	reg.insert(tRegistryMap_0092212C::value_type(category, entry));
	return true;
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
