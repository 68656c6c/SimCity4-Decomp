void RZSTLFree(void *block);
struct G1305N_4F0DE0 { G1305N_4F0DE0 *next, *prev; };
struct G1305D_4F0DE0 {
    G1305N_4F0DE0 *h;
    void Clear_4f0d40();
    __forceinline ~G1305D_4F0DE0()
    {
        G1305N_4F0DE0 *c = h->next;
        while (c != h) {
            G1305N_4F0DE0 *t = c;
            c = c->next;
            RZSTLFree(t);
        }
        h->next = h;
        h->prev = h;
        if (h) RZSTLFree(h);
    }
};
struct G1305LN_4F0DE0 { G1305LN_4F0DE0 *next, *prev; G1305D_4F0DE0 *d; };
struct G1305G_4F0DE0 {
    char unknown_0x00[0x1c];
    G1305LN_4F0DE0 *h;
    int cnt;
    void Purge(char keep);
};
#pragma code_seg(".text$004F0DE0")
void G1305G_4F0DE0::Purge(char keep)
{
    G1305LN_4F0DE0 *hd = h;
    G1305LN_4F0DE0 *n = hd->next;
    while (n != hd) {
        G1305D_4F0DE0 *d = n->d;
        d->Clear_4f0d40();
        if (keep) {
            n = n->next;
        } else {
            G1305LN_4F0DE0 *nx = n->next;
            G1305LN_4F0DE0 *pv = n->prev;
            pv->next = nx;
            nx->prev = pv;
            RZSTLFree(n);
            n = nx;
            delete d;
            --cnt;
        }
    }
}
#pragma code_seg()




