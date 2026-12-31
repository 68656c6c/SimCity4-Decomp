struct G110O_00516800 { virtual void v0(); virtual void v1(); virtual void Rel(); };
struct G110N_00516800 { G110N_00516800 *next; G110N_00516800 *prev; G110O_00516800 *obj; };
void RZSTLFree(void *block);
struct G110_00516800 {
    void ReleaseControllerList(G110N_00516800 **l);
};
#pragma code_seg(".text$00516800")
void G110_00516800::ReleaseControllerList(G110N_00516800 **l)
{
    G110N_00516800 *n = (*l)->next;
    while (n != *l) {
        n->obj->Rel();
        n = n->next;
    }
    n = (*l)->next;
    while (n != *l) {
        G110N_00516800 *c = n;
        n = n->next;
        RZSTLFree(c);
    }
    (*l)->next = *l;
    (*l)->prev = *l;
}
#pragma code_seg()
