// flags: o1
// Small methods of a browser-side service class (vtable 0x00ACCE48; inferred).
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"

struct H7Ht { unsigned Hash(const cRZString &k);   // 0x008FE87E
	char c; };
struct EqH { bool operator()(const cRZString &a, const cRZString &b) const;   // 0x0063C020
	char c; };
struct sNodeF90 { sNodeF90 *next; cRZString key; };
class cTreeF90
{
public:
	H7Ht hasher;
	EqH eq;
	char unknown_0x02[2];
	std::vector<sNodeF90 *> buckets;
	void *Find(const cRZString &key);   // 0x008FEAD9
};

#pragma code_seg(".text$008FEAD9")
void *cTreeF90::Find(const cRZString &key)
{
	unsigned h = hasher.Hash(key);
	sNodeF90 *p = buckets[h % buckets.size()];
	while (p)
	{
		if (eq(p->key, key))
			break;
		p = p->next;
	}
	return p;
}
#pragma code_seg()
