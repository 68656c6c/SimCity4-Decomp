//@@block 00578230
struct G80O_00578230 { virtual void o0(); virtual void AddRef(); };
struct G80N_00578230 { G80N_00578230 *next; G80N_00578230 *prev; G80O_00578230 *val; };
static bool Has_00578230(G80N_00578230 *h, G80O_00578230 *p) {
    G80N_00578230 *f = h->next;
    while (f != h && f->val != p) f = f->next;
    return f != h;
}
#include <list>
#include <algorithm>
struct G80L_00578230 {
  char pad_0xad[0xc]; std::list<G80O_00578230 *> lb; bool useA; std::list<G80O_00578230 *> la;
  void Add(G80O_00578230 *p);
};
#pragma code_seg(".text$00578230")
void G80L_00578230::Add(G80O_00578230 *p)
{
    if (useA)
    {
        la.push_back(p);
    }
    else
    {
        if (std::find(lb.begin(), lb.end(), p) == lb.end())
        {
            lb.push_back(p);
            p->AddRef();
        }
    }
}
#pragma code_seg()




