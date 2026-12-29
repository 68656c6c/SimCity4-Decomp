// flags: vc6pp
typedef int (*Fn)(int);
struct Ent_0086D480 { int f0, f4, f8; int rest[62]; };
extern Ent_0086D480 *g_b50900_0086D480;
struct Obj { short f0; short id; Fn fn; };
#pragma code_seg(".text$0086D480")
extern "C" int FUN_0086d480(Obj *o)
{
	Fn f = o->fn;
	if (f)
		return f(g_b50900_0086D480[o->id].f8);
	return -1;
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
