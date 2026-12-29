//@@block 00555B10
















#include <list>
#define VV1_555B10(a) virtual void a();
#define VV4_555B10(a) VV1_555B10(a##0) VV1_555B10(a##1) VV1_555B10(a##2) VV1_555B10(a##3)
#define VV16_555B10_00555B10(a) VV4_555B10(a##A) VV4_555B10(a##B) VV4_555B10(a##C) VV4_555B10(a##D)
struct Grp_555B10_00555B10 { char pad_0xad[0x50]; std::list<int> l; };
struct Base_555B10_00555B10 {
    VV16_555B10_00555B10(a) VV16_555B10_00555B10(b) VV16_555B10_00555B10(c) VV16_555B10_00555B10(d) VV16_555B10_00555B10(e) VV16_555B10_00555B10(f)
    VV16_555B10_00555B10(g) VV16_555B10_00555B10(h) VV16_555B10_00555B10(i) VV16_555B10_00555B10(j) VV16_555B10_00555B10(k) VV16_555B10_00555B10(l)
    virtual void Add(int v);
    void SetAutomataGroup_50F140(Grp_555B10_00555B10 *g);
};
struct Veh_555B10_00555B10 : Base_555B10_00555B10 {
    void SetAutomataGroup(Grp_555B10_00555B10 *g);
};
#pragma code_seg(".text$00555B10")
void Veh_555B10_00555B10::SetAutomataGroup(Grp_555B10_00555B10 *g)
{
    Base_555B10_00555B10::SetAutomataGroup_50F140(g);
    if (g && !g->l.empty()) {
        for (std::list<int>::iterator it = g->l.begin(); it != g->l.end(); ++it)
            Add(*it);
    }
}















































































