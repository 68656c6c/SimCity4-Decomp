// flags: vc6pp
struct Dr9_0086D970 { char p0[0xc8]; int h; char p1[0xfc - 0xcc]; int (*getpos)(int h); char p2[4]; };
extern Dr9_0086D970 *g_b50900_0086D970;
#pragma code_seg(".text$0086D970")
int G20GetCurFrame_0086D970(int i)
{
    return g_b50900_0086D970[i].getpos(g_b50900_0086D970[i].h);
}
#pragma code_seg()
// submitted: noratheexplora; model claude-opus-5-5
