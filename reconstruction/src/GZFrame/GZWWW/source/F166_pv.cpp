// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>

struct sStrQ166
{
	void *vt;
	std::string s;
	uint32_t rc;
	sStrQ166();   // 0x00578390
};
struct cSvcQ166
{
	static void *operator new(size_t size);   // 0x005E55E0
	cSvcQ166();   // 0x008FE5F9
	char data[0x1c];
};
struct cIfZ { virtual void z0(); virtual void Notify(cSvcQ166 *p); };
class cHtmlParserView2
{
public:
	bool F8FF725(cIfZ *a);
};

#pragma code_seg(".text$008FF725")
bool cHtmlParserView2::F8FF725(cIfZ *a)
{
	cSvcQ166 *p = new cSvcQ166;
	sStrQ166 str;
	a->Notify(p);
	return true;
}
#pragma code_seg()
