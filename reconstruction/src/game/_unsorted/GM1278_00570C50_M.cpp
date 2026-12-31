

#pragma code_seg(".text$00570C50")
struct G1278I_00570C50 { virtual void v0(); virtual void v1(); virtual void Release(); };
void __cdecl G1278Free_00570C50(void *p);
struct G1278R_00570C50 { G1278I_00570C50 *p; ~G1278R_00570C50() { if (p) p->Release(); } };
struct G1278B_00570C50 { void *p; int x, y; ~G1278B_00570C50() { if (p) G1278Free_00570C50(p); } };
struct G1278Val_00570C50 { G1278R_00570C50 p08; G1278R_00570C50 p0c; int pad[5]; G1278B_00570C50 p24; G1278B_00570C50 p30; };
struct G1278N_00570C50 { G1278N_00570C50 *next; G1278N_00570C50 *prev; G1278Val_00570C50 v; };
struct G1278_00570C50 {
	G1278N_00570C50 *head;
	void Clear_00570C50();
};
void G1278_00570C50::Clear_00570C50()
{
	G1278N_00570C50 *n = head->next;
	while (n != head) {
		G1278N_00570C50 *cur = n;
		n = n->next;
		cur->v.G1278Val_00570C50::~G1278Val_00570C50();
		G1278Free_00570C50(cur);
	}
	head->next = head;
	head->prev = head;
}
#pragma code_seg()





