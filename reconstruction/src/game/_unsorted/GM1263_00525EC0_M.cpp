

#pragma code_seg(".text$00525EC0")
void __cdecl Free_00525EC0(void *p);
struct I_00525EC0 { virtual void v0(); virtual void v1(); virtual void Release(); };
struct N_00525EC0 { N_00525EC0 *next, *prev; I_00525EC0 *a, *b; };
struct C_00525EC0 { N_00525EC0 *head; void Clear(); };
void C_00525EC0::Clear()
{
	N_00525EC0 *n = head->next;
	while (n != head) {
		N_00525EC0 *cur = n;
		n = n->next;
		I_00525EC0 *o = cur->b; if (o) o->Release();
		I_00525EC0 *o2 = cur->a; if (o2) o2->Release();
		Free_00525EC0(cur);
	}
	head->next = head;
	head->prev = head;
}
#pragma code_seg()





