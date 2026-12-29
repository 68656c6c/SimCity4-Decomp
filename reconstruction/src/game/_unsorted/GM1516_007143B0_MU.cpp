//@@block 007143B0

struct N_714_007143B0 { int color; N_714_007143B0 *parent; N_714_007143B0 *left; N_714_007143B0 *right; unsigned int key; unsigned int val; };
struct M_714_007143B0 {
    N_714_007143B0 *header; unsigned int count; int cmp;
    N_714_007143B0 *find(unsigned int k) {
        N_714_007143B0 *y = header;
        N_714_007143B0 *x = header->parent;
        while (x != 0) {
            if (!(x->key < k)) { y = x; x = x->left; }
            else x = x->right;
        }
        return (y == header || k < y->key) ? header : y;
    }
};
struct El_714_007143B0 { M_714_007143B0 m; char pad_0xc[0x1c - 12]; };
struct Out_714_007143B0 { unsigned int *b; unsigned int *e; unsigned int *cap; void assign(unsigned int n, const unsigned int &v); };
struct C_714_007143B0 {
    char pad_0xad[0x70]; El_714_007143B0 *eb; El_714_007143B0 *ee; El_714_007143B0 *ec;
    void GetOccupantCountForAllSubnetworks(unsigned int key, Out_714_007143B0 *out);
};
#pragma code_seg(".text$007143B0")
void C_714_007143B0::GetOccupantCountForAllSubnetworks(unsigned int key, Out_714_007143B0 *out)
{
    int n = ee - eb;
    out->assign(n, 0);
    for (int i = 1; i < n; i++)
    {
        M_714_007143B0 &m = eb[i].m;
        N_714_007143B0 *it = m.find(key);
        if (it != m.header)
            out->b[i] = it->val;
    }
}
#pragma code_seg()










