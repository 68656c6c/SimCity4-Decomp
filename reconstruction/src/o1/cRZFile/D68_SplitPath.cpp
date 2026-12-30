// flags: o1
// File time, temp path, volume name, wildcard string match.
#include <list>
#include <string.h>
#include <string>
#include "cRZString.h"

void *newSvc(unsigned int size);   // 0x005E55E0
void RZFree(void *p);              // 0x005E5620
bool RZSplitPath(const char *path, char (*parts)[260], int *count);   // 0x00917D1A

// (the parts of a path into an array of strings; surplus parts are inserted
// into the last string)
#pragma code_seg(".text$0091958B")
bool RZSplitPathStrings(const cRZString *path, cRZString *out, int *count)
{
	char *base = (char *)newSvc(0x2080);
	int n;
	char *p;
	bool r;
	const char *ps = path->c_str();
	n = 32;
	r = false;
	if (RZSplitPath(ps, (char (*)[260])base, &n))
	{
		if (*count > n)
			*count = n;
		p = base;
		int &i = (int &)path;
		i = 0;
		if (*count > 0) {
			cRZString *o = out;
			do {
				{
					cRZString t(p);
					*o = t;
				}
				i++;
				o++;
				p += 260;
			} while (*(int *)&i < *count);
		}
		if (i < n)
		{
			p = base + i * 260;
			i = n - i;
			do {
				out[*count - 1].insert((size_t)0, p);
				p += 260;
			} while (--i);
		}
		r = true;
	}
	else
		*count = 0;
	RZFree(base);
	return r;
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
// replaces: src/o1/cRZFile/D68_SplitPath.cpp
