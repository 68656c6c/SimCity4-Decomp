// flags: o1
// A parse-state record with one string (names inferred): constructor.
#include <string>
#include "cBrowserString.h"

struct cParseRec
{
	uint32_t a, b, c;
	cBrowserString text;
	uint32_t d, e, f, g, h, i;
	cParseRec();
};

#pragma code_seg(".text$0094D490")
cParseRec::cParseRec()
{
	a = 0;
	b = 0;
	c = 0;
	text.Construct();
	d = 0;
	e = 0;
	f = 0;
	g = 0;
	h = 0;
	i = 0;
	text.Str().clear();
}
#pragma code_seg()
