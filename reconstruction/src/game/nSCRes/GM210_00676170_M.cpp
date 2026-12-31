#include "cParseError.h"
struct G210El_00676170 { int a; const char* s; int c, d, e; };
struct G210Vec_00676170 { G210El_00676170* b; G210El_00676170* e; };
struct G210O_00676170 { int p[3]; int ver; };
int __cdecl FUN_009ef84a(const char* s);
#pragma code_seg(".text$00676170")
struct G210_00676170 {
	static void __stdcall Parse(G210Vec_00676170* v, G210O_00676170* o);
};
void __stdcall G210_00676170::Parse(G210Vec_00676170* v, G210O_00676170* o) {
	G210El_00676170* p = v->b;
	if (v->e - (G210El_00676170*)p != 2) {
		throw nSCRes::cParseError("wrong number of arguments");
	}
	p = (G210El_00676170*)p[1].s;
	o->ver = FUN_009ef84a((const char*)p);
}
#pragma code_seg()
