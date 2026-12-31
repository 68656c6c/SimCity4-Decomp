struct Hd { int p0; Hd* c; Hd* n; Hd* r; };
struct Nd;
struct In { Hd* h; int cnt; void Free(Nd* e); void F18b10(Nd* a); };
struct Nd { int p0, p4; Nd* next; Nd* child; int p10; In in; };
struct Lf { int p0; int p4; Lf* next; Nd* e; };
void RZSTLFree(void *block);
struct Tr_41974 { void Erase(Nd* n); };
#pragma code_seg(".text$00419740")
void Tr_41974::Erase(Nd* n)
{
	while (n != 0) {
		Erase(n->child);
		Nd* nx = n->next;
		In* i = &n->in;
		if (i->cnt != 0) {
			Lf* e = (Lf*)i->h->c;
			while (e != 0) {
				i->F18b10(e->e);
				Lf* t = e->next;
				RZSTLFree(e);
				e = t;
			}
			i->h->n = i->h;
			i->h->c = 0;
			i->h->r = i->h;
			i->cnt = 0;
		}
		if (i->h != 0) RZSTLFree(i->h);
		RZSTLFree(n);
		n = nx;
	}
}
#pragma code_seg()




