//@@block 005E9410
struct G234Nd_005E9410_005E9410 { int color; G234Nd_005E9410_005E9410* parent; G234Nd_005E9410_005E9410* left; G234Nd_005E9410_005E9410* right; unsigned key; };
struct G234Set_005E9410_005E9410 {
	G234Nd_005E9410_005E9410* hdr; unsigned count;
	void Erase_0046F820(G234Nd_005E9410_005E9410* n);
	void Ins_0049A050(void* out, const void* v);
};
struct G234Vec_005E9410_005E9410 { unsigned* s; unsigned* e; unsigned* c; };
void __cdecl G234_Fill_005FF510_005E9410(void* a, unsigned id, G234Vec_005E9410_005E9410* v);
struct cSC4Occupant_005E9410 { virtual void v0_005E9410(); virtual void v1_005E9410(); virtual void v2_005E9410(); virtual void v3(); virtual void v4(); virtual void v5_005E9410(); virtual void* Get(); bool GetOccupantGroups(G234Set_005E9410_005E9410* st); };
void __cdecl G234_Free_0090CF63_005E9410(void*);
#pragma code_seg(".text$005E9410")
bool cSC4Occupant_005E9410::GetOccupantGroups(G234Set_005E9410_005E9410* st)
{
	if (st->count) {
		st->Erase_0046F820(st->hdr->parent);
		st->hdr->left = st->hdr;
		st->hdr->parent = 0;
		st->hdr->right = st->hdr;
		st->count = 0;
	}
	void* g = Get();
	G234Vec_005E9410_005E9410 vec;
	vec.s = 0; vec.e = 0; vec.c = 0;
	G234_Fill_005FF510_005E9410(g, 0xaa1dd396, &vec);
	unsigned n = vec.e - vec.s;
	for (unsigned i = 0; i < n; i++) {
		unsigned v = vec.s[i];
		if (v) {
			G234Nd_005E9410_005E9410* y = st->hdr;
			G234Nd_005E9410_005E9410* x = st->hdr->parent;
			while (x) {
				if (x->key >= v) { y = x; x = x->left; }
				else x = x->right;
			}
			if (y == st->hdr || v < y->key) y = st->hdr;
			if (y == st->hdr) {
				struct { int a; int b; } out;
				st->Ins_0049A050(&out, &v);
			}
		}
	}
	bool r = st->count != 0;
	if (vec.s) G234_Free_0090CF63_005E9410(vec.s);
	return r;
}
#pragma code_seg()






