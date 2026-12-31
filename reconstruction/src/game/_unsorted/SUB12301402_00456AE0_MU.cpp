// Callback of cSC4App::LoadRegistry (004584A0) for each entry of the "DBSegmentDirectoryFiles" section: registers the
// entry as a directory of database segment files.
#define SC4_MODEL_RZSTRING_INLINE_CTOR
#define SC4_MODEL_RZSTRING_NV
#include "models/RZString.h"

class cIGZRegistry_00456AE0 : public cIGZUnknown
{
public:
	virtual bool Register(const cIGZString &spec) = 0;
	virtual bool Unregister(const cIGZString &spec) = 0;
	virtual bool Lookup(const char *category, const cIGZString *name, cIGZString *out) = 0;
	virtual bool MakeRegistryName(const char *base, const cIGZString *a, const cIGZString *b, cIGZString *out) = 0;
};

class cIGZFramework : public cIGZUnknown
{
public:
	virtual bool AddSystemService(void *service) = 0;
	virtual bool RemoveSystemService(void *service) = 0;
	virtual bool GetSystemService(uint32_t srvid, uint32_t iid, void **out) = 0;
};
cIGZFramework *RZGetFramework();  // 0x008793EC

class cRegistryPtr_00456AE0   // system-service pointer to cIGZRegistry
{
public:
	cRegistryPtr_00456AE0() : p(0)
	{
		cIGZFramework *fw = RZGetFramework();
		if (fw)
			fw->GetSystemService(0x25076B9E, 0xA237613C, (void **)&p);
	}
	~cRegistryPtr_00456AE0();   // 0x00456A60
	cIGZRegistry_00456AE0 *operator->() const { return p; }
	cIGZRegistry_00456AE0 *p;
};

#pragma code_seg(".text$00456AE0")
void RegisterDBSegmentDirectoryCallback_00456AE0(cRZString *key, cRZString *value, void *)
{
	cRegistryPtr_00456AE0 reg;
	cRZString name;
	if (!reg->MakeRegistryName("CN_DBSDF", key, value, &name))
		return;
	// this test is in the original, although nothing follows it: only with three ways out, each with its own destructor of
	// name, does cl keep the vtable address in a register (00456B43)
	if (!reg->Register(name))
		return;
}
#pragma code_seg()
