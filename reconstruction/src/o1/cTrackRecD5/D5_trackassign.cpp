// flags: o1
// MATCH 00943112: orig 497 B, ours 497 B; byte-identical
#include <new>
#include <list>
#include <vector>
#include <algorithm>
#include "gzcom.h"
#include <string>
#include "cRZString.h"

// string temporary whose destructor drops the vptr store (ctor 0x00408480)
struct sStrCD5 { virtual void V0(); std::string s; uint32_t rc; sStrCD5(const char *p); };

struct RefHD5
{
	void *p;
	RefHD5 &Assign(void *np);   // 0x005447B0
	__forceinline RefHD5 &operator=(const RefHD5 &o) { if (&o != this) Assign(o.p); return *this; }
};
struct AutoRefD5
{
	void *p;
	AutoRefD5 &operator=(void *np);   // 0x0094909A
	__forceinline AutoRefD5 &operator=(const AutoRefD5 &o) { if (&o != this) *this = o.p; return *this; }
};
struct Vec78D5 { char d[4]; Vec78D5 &operator=(const Vec78D5 &o); };   // 0x009434EC
struct Vec98D5 { char d[4]; Vec98D5 &operator=(const Vec98D5 &o); };   // 0x009435B4
struct VecA0D5 { uint32_t d[3]; VecA0D5 &operator=(const VecA0D5 &o); };   // 0x00943376
struct VecB4D5 { uint32_t d[3]; VecB4D5 &operator=(const VecB4D5 &o); };   // 0x00943303
struct RecC8D5 { uint32_t d[14]; RecC8D5 &operator=(const RecC8D5 &o); };   // 0x009436BF

struct cTrackRecD5
{
	char unknown_0x00[0x20];
	cRZString name;       // +0x20
	RefHD5 h34;
	uint32_t m38, m3c, m40, m44, m48, m4c, m50, m54;
	uint8_t b58;
	uint32_t m5c;
	uint8_t b60;
	uint32_t m64, m68, m6c, m70, m74;
	Vec78D5 v78;
	RefHD5 h7c, h80, h84, h88, h8c, h90, h94;
	Vec98D5 v98;
	uint8_t b9c, b9d, b9e;
	VecA0D5 va0;
	AutoRefD5 aac, ab0;
	VecB4D5 vb4;
	uint32_t mc0;
	uint8_t bc4;
	RecC8D5 rc8;
	uint8_t b100;
	cTrackRecD5 &Assign(const cTrackRecD5 &o);
};

#pragma code_seg(".text$00943112")
cTrackRecD5 &cTrackRecD5::Assign(const cTrackRecD5 &o)
{
	name = o.name;
	h34 = o.h34;
	m38 = o.m38; m3c = o.m3c; m40 = o.m40; m44 = o.m44; m48 = o.m48; m4c = o.m4c; m50 = o.m50; m54 = o.m54;
	b58 = o.b58;
	m5c = o.m5c;
	b60 = o.b60;
	m64 = o.m64; m68 = o.m68; m6c = o.m6c; m70 = o.m70; m74 = o.m74;
	v78 = o.v78;
	h7c = o.h7c; h80 = o.h80; h84 = o.h84; h88 = o.h88; h8c = o.h8c; h90 = o.h90; h94 = o.h94;
	v98 = o.v98;
	b9c = o.b9c; b9d = o.b9d; b9e = o.b9e;
	va0 = o.va0;
	aac = o.aac;
	ab0 = o.ab0;
	vb4 = o.vb4;
	mc0 = o.mc0;
	bc4 = o.bc4;
	rc8 = o.rc8;
	b100 = o.b100;
	return *this;
}
#pragma code_seg()
