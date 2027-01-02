// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>

struct cMsgQ
{
	virtual void m0(); virtual void m1(); virtual void m2(); virtual void m3();
	virtual uint32_t GetType();          // 4 (+0x10)
	virtual void m5(); virtual void m6(); virtual void m7(); virtual void m8(); virtual void m9();
	virtual void m10(); virtual void m11(); virtual void m12(); virtual void m13();
	virtual int GetData2();              // 14 (+0x38)
	virtual void m15(); virtual void m16(); virtual void m17(); virtual void m18(); virtual void m19();
	virtual void *GetVoid3();            // 20 (+0x50)
};
struct cPVQ { void F8FFBFC(void *v); };   // 0x008FFBFC
class cPVIf4
{
public:
	virtual void i0();
	bool DoMessage(cMsgQ *m);
};

#pragma code_seg(".text$008FFF4E")
bool cPVIf4::DoMessage(cMsgQ *m)
{
	if (m->GetType() != 0x75758483)
		return false;
	bool b = m->GetData2() != 0;
	void *v = m->GetVoid3();
	if (b)
		((cPVQ *)((char *)this - 4))->F8FFBFC(v);
	return true;
}
#pragma code_seg()
