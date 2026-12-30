// flags: o1
#include <string.h>
#include <string>
#include <list>
#include <vector>
#include "gzcom.h"
struct sPair2
{
	std::string a;
	std::string b;
};

struct sInts16
{
	int v[16];
};

// an entry of the browser's lookup tables (0x94 bytes; names inferred)
struct sEntry94
{
	sEntry94();                              // 0x008F883E
	~sEntry94();                             // 0x008F8875
	sEntry94(const sEntry94 &o);             // 0x008F87C6
	sEntry94 &operator=(const sEntry94 &o);  // 0x008F88C7

	std::string s0;
	std::vector<sPair2> v;
	std::string s1;
	std::string s2;
	std::string s3;
	std::string s4;
	int i48;
	int i4c;
	sInts16 arr;
	int i90;
};

#pragma code_seg(".text$008F883E")
sEntry94::sEntry94()
{
}

#pragma code_seg(".text$008F8875")
sEntry94::~sEntry94()
{
}

#pragma code_seg(".text$008F87C6")
sEntry94::sEntry94(const sEntry94 &o) : s0(o.s0), v(o.v), s1(o.s1), s2(o.s2), s3(o.s3), s4(o.s4), i48(o.i48), i4c(o.i4c), arr(o.arr), i90(o.i90)
{
}

#pragma code_seg(".text$008F88C7")
sEntry94 &sEntry94::operator=(const sEntry94 &o)
{
	s0 = o.s0;
	v = o.v;
	s1 = o.s1;
	s2 = o.s2;
	s3 = o.s3;
	s4 = o.s4;
	i48 = o.i48;
	i4c = o.i4c;
	for (int k = 0; k < 16; k++)
		arr.v[k] = o.arr.v[k];
	i90 = o.i90;
	return *this;
}

#pragma code_seg()
