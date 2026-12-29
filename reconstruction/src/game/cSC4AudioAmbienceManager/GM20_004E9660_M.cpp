struct G20Lay { virtual void d0(); virtual void d1(); virtual void Rel(); virtual void d3(); virtual void d4(); virtual void Clear(); };
struct G20Node { G20Node *next, *prev; G20Lay *data; };
void __cdecl F0090cf63(G20Node *n);
struct G20Amb { char pad_0xad[0x2c]; G20Node *head; bool RemoveAll(); };
#pragma code_seg(".text$004E9660")
bool G20Amb::RemoveAll()
{
	G20Node *h = head;
	G20Node *n = h->next;
	while (n != h) {
		G20Lay *l = n->data;
		l->Clear();
		l->Rel();
		G20Node *nx = n->next;
		G20Node *pv = n->prev;
		pv->next = nx;
		nx->prev = pv;
		F0090cf63(n);
		n = nx;
	}
	return true;
}
#pragma code_seg()
