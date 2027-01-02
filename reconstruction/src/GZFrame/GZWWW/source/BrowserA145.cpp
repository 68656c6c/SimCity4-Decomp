// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cIGZString.h"


extern "C" const char *G_B1613C;
extern "C" const char *G_B16140;
// std::string whose copy constructor is the game-code copy (0x00408A20)
struct sStr30 : public std::string
{
	sStr30() {}
	sStr30(const sStr30 &o);
	sStr30 &operator=(const sStr30 &o);   // 0x00408C40
};

struct sRec94
{
	char unknown_0x00[0xc];
	std::vector<std::string> v;
	char pad_0x18[0x30 - 0x18];
	std::string a;
	std::string b;
	char pad_0x48[0x94 - 0x48];
};
struct cV
{
	char unknown_0x00[0x1c];
	std::vector<sRec94> items;
	int F6D93(const sRec94 &k);
	unsigned F9A07();   // 0x008F9A07
	unsigned F9A92(unsigned limit, const std::string *filter);
};

#pragma code_seg(".text$008F6D93")
int cV::F6D93(const sRec94 &k)
{
	unsigned n = items.size();
	for (unsigned i = 0; i < n; i++)
	{
		sRec94 &a = items[i];
		if (a.v.empty() || k.v.empty()) continue;
		if (a.v.front() != k.v.front()) continue;
		if (a.a != k.a) continue;
		if (!(a.b != k.b)) return i;
	}
	return -1;
}

#pragma code_seg(".text$008F7752")
bool __stdcall F7752(const sStr30 &a, sStr30 *b)
{
	sStr30 t(a);
	*b = t;
	return true;
}

#pragma code_seg()
