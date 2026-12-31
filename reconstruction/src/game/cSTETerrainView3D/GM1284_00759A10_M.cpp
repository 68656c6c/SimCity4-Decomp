struct G1284_N_00759A10 { G1284_N_00759A10 *next; G1284_N_00759A10 *prev; };
struct G1284_L_00759A10 { G1284_L_00759A10 *next; G1284_L_00759A10 *prev; int key; G1284_N_00759A10 *h; };
void RZSTLFree(void *block);
#pragma code_seg(".text$00759A10")
G1284_L_00759A10 ** __stdcall G1284_F_00759A10(G1284_L_00759A10 **out, G1284_L_00759A10 *first, G1284_L_00759A10 *last)
{
    while (first != last) {
        G1284_L_00759A10 *n = first;
        first = first->next;
        G1284_L_00759A10 *nx = n->next;
        G1284_L_00759A10 *pv = n->prev;
        pv->next = nx;
        nx->prev = pv;
        G1284_N_00759A10 *c = n->h->next;
        while (c != n->h) {
            G1284_N_00759A10 *t = c;
            c = c->next;
            RZSTLFree(t);
        }
        n->h->next = n->h;
        n->h->prev = n->h;
        if (n->h)
            RZSTLFree(n->h);
        RZSTLFree(n);
    }
    *out = last;
    return out;
}
#pragma code_seg()




