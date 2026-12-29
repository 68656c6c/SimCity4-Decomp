//@@block 007598A0























































#pragma code_seg(".text$007598A0")
struct G1278L_007598A0 { G1278L_007598A0 *next, *prev; };
struct G1278N_007598A0 {
    G1278N_007598A0 *next, *prev;
    int pad0;
    G1278L_007598A0 *inner;
};
void __cdecl G1278Free_007598A0(void *p);
struct G1278B_007598A0 {
    G1278N_007598A0 *head;
    void Clear_007598A0();
};
void G1278B_007598A0::Clear_007598A0()
{
    G1278N_007598A0 *n = head->next;
    while (n != head) {
        G1278N_007598A0 *cur = n;
        n = n->next;
        G1278L_007598A0 *in = cur->inner;
        G1278L_007598A0 *x = in->next;
        while (x != cur->inner) {
            G1278L_007598A0 *t = x;
            x = x->next;
            G1278Free_007598A0(t);
        }
        cur->inner->next = cur->inner;
        cur->inner->prev = cur->inner;
        if (cur->inner) G1278Free_007598A0(cur->inner);
        G1278Free_007598A0(cur);
    }
    head->next = head;
    head->prev = head;
}










