struct G43G_N { char unknown_0x00[4]; unsigned char val; char pad5; unsigned char key; char pad_0x7[0x14-7]; G43G_N *next; };
struct G43G_R { G43G_N **row; char unknown_0x04[8]; };
struct G43G { char unknown_0x00[0x7c]; G43G_R *tab; unsigned GetConnectionCount(unsigned key, int r, int c); };
#pragma code_seg(".text$00710370")
unsigned G43G::GetConnectionCount(unsigned key, int r, int c)
{
    G43G_N *n = tab[r].row[c];
    while (n) {
        if (n->key == key) return n->val;
        n = n->next;
    }
    return 0;
}
#pragma code_seg()
