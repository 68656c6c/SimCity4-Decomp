// flags: o1
// First image family (inferred): the converter front end that tries the
// loaders in turn.
#include <string>
#include "gzcom.h"
#include "cRZString.h"

struct tStrmQ
{
	virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
	virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
	virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
	virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
	virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
	virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
	virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
	virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
	virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
	virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
	virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
	virtual bool SDC(uint32_t a);          // +0xDC
};

struct tConvLoad
{
	bool TryLoaderA(tStrmQ *s, uint32_t a);        // 0x00978E35
	bool TryLoaderB(tStrmQ *s, uint32_t a);// 0x00978A69
	bool LoadFromRecord(tStrmQ *s, uint32_t a);
};

struct tFmt
{
	uint32_t a, b;
	tFmt(int v);          // 0x0044A490
	tFmt(const tFmt &o) : a(o.a), b(o.b) {}
};

class tConvC : public cIGZUnknown
{
public:
	tConvC(tFmt f);       // 0x009780DC (second argument pair is passed by value)
	virtual bool QueryInterface(uint32_t iid, void **out);
	virtual uint32_t AddRef();
	virtual uint32_t Release();
	bool LoadNamed(cRZString &name, uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // 0x0097878C
	char pad_0x4[0x38 - 4];
};

#pragma code_seg(".text$00979171")
bool tConvLoad::LoadFromRecord(tStrmQ *s, uint32_t a)
{
	if (TryLoaderA(s, a))
		return true;
	if (!s->SDC(0))
		return false;
	bool r = TryLoaderB(s, a) != 0;
	return r;
}

#pragma code_seg(".text$009790ED")
bool __stdcall LoadFromFile(const cIGZString &name, void **out, uint32_t a, uint32_t b, uint32_t c, uint32_t d)
{
	tConvC *conv = new tConvC(tFmt(1));
	bool ok;
	{
		cRZString s(name);
		ok = conv->LoadNamed(s, a, b, c, d);
	}
	if (ok)
		ok = conv->QueryInterface(0x20732180, out);
	return ok;
}
#pragma code_seg()
