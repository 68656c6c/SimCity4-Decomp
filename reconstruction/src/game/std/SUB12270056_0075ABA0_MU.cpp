#include <vector>
struct L876_0075ABA0 { void* node; void Clear(); };
struct Cell876_0075ABA0 { char p[0x14]; struct { short a; unsigned short v; } s[3]; int pad; };
struct D876_0075ABA0 { char p[0x6c]; Cell876_0075ABA0* cells; };
extern std::vector<L876_0075ABA0> g_lists876_0075ABA0;
extern std::vector<bool> g_flags876_0075ABA0;
extern unsigned g_b4c74c_0075ABA0;
extern unsigned g_b4c744_0075ABA0;
struct T876_0075ABA0 {
    char p[0x20]; D876_0075ABA0* d;
    void Emit_0075ABA0(L876_0075ABA0* out, unsigned v, unsigned a, unsigned b);
    void F(int idx);
};
#ifndef IDXT
#define IDXT int
#endif
#pragma code_seg(".text$0075ABA0")
void T876_0075ABA0::F(int idx)
{
    Cell876_0075ABA0* cells = d->cells;
    L876_0075ABA0* out = &g_lists876_0075ABA0[idx];
    out->Clear();
    g_flags876_0075ABA0[idx] = false;
    unsigned start;
    for (int k = 0; k < 3; k++)
    {
        unsigned cur = 0;
        unsigned pos = g_b4c74c_0075ABA0 * idx;
        for (unsigned i = 0; i < g_b4c74c_0075ABA0; i++)
        {
            for (int j = 0; j < 2; j++)
            {
                if (cur == 0)
                {
                    cur = cells[pos].s[k].v;
                    if (cur != 0)
                        start = i;
                }
                else
                {
                    unsigned short* pv = &cells[pos].s[k].v;
                    if (cur != *pv)
                    {
                        Emit_0075ABA0(out, cur, start, j == 0 ? i - 1 : i);
                        cur = *pv;
                        if (cur != 0)
                            start = i;
                    }
                }
                if (j == 0)
                    pos += g_b4c74c_0075ABA0;
                else
                    pos -= g_b4c744_0075ABA0;
            }
        }
        if (cur)
            Emit_0075ABA0(out, cur, start, g_b4c744_0075ABA0);
    }
}
#pragma code_seg()
// submitted: draft6-a; model claude-opus-5-5
// improves: 0075ABA0
// submitted: alfrothull; model claude-opus-5-6
