// flags: o1
// cGZWinF2 (grid/tree window, class name from dec/f53_winf.cpp): stand-in with
// only the members the functions here touch.
#include <stddef.h>
#include <map>
#include "cGZWinF2.h"

typedef int int32_t;
typedef unsigned int uint32_t;

#pragma code_seg(".text$009D3312")
void cGZWinF2::EnsureRoot()
{
	if (root == 0)
	{
		cItemF2 *n = new cItemF2();
		n->id = 0;
		n->b44 = true;
		n->b45 = true;
		n->b46 = false;
		n->parent = 0;
		n->f1C = 0;
		n->b4B = false;
		n->f3C = 2;
		n->f40 = 3;
		n->f34 = 0;
		n->f38 = 1;
		n->obj = defObj;
		n->f24 = defaultColors[0];
		n->f28 = defaultColors[2];
		n->f2C = defaultColors[1];
		n->f30 = defaultColors[3];
		int32_t key = f0DC++;
		root = n;
		items[key] = n;
	}
}
#pragma code_seg()
