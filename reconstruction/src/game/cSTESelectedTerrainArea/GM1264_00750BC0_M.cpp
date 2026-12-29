//@@block 00750BC0

#include <vector>
void *G1264Alloc_0090CF54(unsigned);
struct G1264V_00750BC0 { char d[40]; };
void __cdecl G1264Cons_00750B60(G1264V_00750BC0 *p, const unsigned *o);
struct G1264N_00750BC0 { G1264N_00750BC0 *next; G1264V_00750BC0 v; };
struct G1264T_00750BC0 {
	int pad; std::vector<G1264N_00750BC0*> b; int n;
	void Resize_004F0940(unsigned);
	G1264V_00750BC0 *Ins(const unsigned *o);
};
#pragma code_seg(".text$00750BC0")
G1264V_00750BC0 *G1264T_00750BC0::Ins(const unsigned *o)
{
	Resize_004F0940(n + 1);
	unsigned i = *(unsigned*)o % b.size();
	G1264N_00750BC0 *first = b[i];
	G1264N_00750BC0 *t = (G1264N_00750BC0 *)G1264Alloc_0090CF54(0x2c);
	t->next = 0;
	G1264Cons_00750B60(&t->v, o);
	t->next = first;
	b[i] = t;
	++n;
	return &t->v;
}
#pragma code_seg()





