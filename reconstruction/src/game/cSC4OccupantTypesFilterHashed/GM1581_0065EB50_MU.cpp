//@@block 0065EB50

struct Nd_0065EB50_0065EB50 { Nd_0065EB50_0065EB50 *next; unsigned a; unsigned b; };
struct It_0065EB50_0065EB50 { Nd_0065EB50_0065EB50 *cur; Nd_0065EB50_0065EB50 *Adv_0053DCF0(); };
struct F_0065EB50_0065EB50 { char pad_0xad[0x5c]; It_0065EB50_0065EB50 it; bool Next(unsigned *a, unsigned *b); };
#pragma code_seg(".text$0065EB50")
bool F_0065EB50_0065EB50::Next(unsigned *a, unsigned *b)
{
    It_0065EB50_0065EB50 *p = &it;
    if (!it.cur)
        return false;
    *a = p->cur->a;
    *b = p->cur->b;
    Nd_0065EB50_0065EB50 *n = p->cur->next;
    if (!n)
        n = p->Adv_0053DCF0();
    p->cur = n;
    return true;
}
#pragma code_seg()



