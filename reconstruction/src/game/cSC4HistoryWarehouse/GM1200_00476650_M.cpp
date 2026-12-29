//@@block 00476650
struct G175_L_00476650 { G175_L_00476650 *next, *prev; };
struct G175_N_00476650 { char pad_0xad[0x14]; G175_L_00476650 *list; };
struct G175_It_00476650 { G175_N_00476650 *n; };
struct G175_M_00476650 {
	G175_N_00476650 *endn;
	void Find(G175_It_00476650 *out, const unsigned *k);
};
void G175_Del_00476650(void *p);
struct G175_T_00476650 {
	char pad_0xad[0xc]; G175_M_00476650 m;
	bool F(unsigned key);
};
#pragma code_seg(".text$00476650")
bool G175_T_00476650::F(unsigned key)
{
    G175_It_00476650 it;
    m.Find(&it, &key);
    G175_N_00476650 * c_52 = *(G175_N_00476650 * volatile*)&it.n;
    if (c_52 == m.endn)
    {
        return false;
    }
    G175_L_00476650 *n = c_52->list->next;
    while (n != c_52->list)
    {
        G175_L_00476650 *d = n;
        n = (n->next);
        G175_Del_00476650(d);
    }
    c_52->list->next = c_52->list;
    c_52->list->prev = c_52->list;
    return true;
}
#pragma code_seg()




