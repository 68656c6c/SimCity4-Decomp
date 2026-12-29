// d26 draft batch: tiny getters / helpers 0x424AE0-0x427470
void __cdecl RZFree_90CF63(void *p);            // 0x90CF63
struct d26Ln_00427470 { d26Ln_00427470 *next, *prev; int v; };
struct d26Ls_00427470 { d26Ln_00427470 *h; void PopFront_427470(); };

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg()

#pragma code_seg(".text$00427470")
void d26Ls_00427470::PopFront_427470()
{
    d26Ln_00427470 *n = h->next;
    d26Ln_00427470 *nx = n->next;
    d26Ln_00427470 *pv = n->prev;
    pv->next = nx;
    nx->prev = pv;
    RZFree_90CF63(n);
}
#pragma code_seg()
