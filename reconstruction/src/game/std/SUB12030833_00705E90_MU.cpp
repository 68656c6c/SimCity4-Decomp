#include <map>
#include <list>
struct K705_00705E90 { int x, z; };
struct V705_00705E90 { int a; unsigned int n; };
struct N705_00705E90 { int c; void* p; void* l; void* r; K705_00705E90 k; V705_00705E90 v; };
struct M705_00705E90 { N705_00705E90* hdr; int cnt; N705_00705E90* find(const K705_00705E90&); };
struct S705c_00705E90 {
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual void b0(); virtual void b1(); virtual void b2();
    virtual int Shift(); };
struct S705b_00705E90 {
    virtual void a00(); virtual void a01(); virtual void a02(); virtual void a03();
    virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13();
    virtual void b0(); virtual void b1(); virtual void b2(); virtual void vfn_0x2c();
    virtual void c0();
    virtual S705c_00705E90* Get(); };
struct S705a_00705E90 {
    virtual void a000(); virtual void a001(); virtual void a002(); virtual void a003();
    virtual void a010(); virtual void a011(); virtual void a012(); virtual void a013();
    virtual void a100(); virtual void a101(); virtual void a102(); virtual void a103();
    virtual void a110(); virtual void a111(); virtual void a112(); virtual void a113();
    virtual void a200(); virtual void a201(); virtual void a202(); virtual void a203();
    virtual void a210(); virtual void a211(); virtual void a212(); virtual void a213();
    virtual void a300(); virtual void a301(); virtual void a302(); virtual void a303();
    virtual void a310(); virtual void a311(); virtual void a312(); virtual void a313();
    virtual S705b_00705E90* Get(int); };
struct S705m_00705E90 {
    virtual void a000(); virtual void a001(); virtual void a002(); virtual void a003();
    virtual void a010(); virtual void a011(); virtual void a012(); virtual void a013();
    virtual void a100(); virtual void a101(); virtual void a102(); virtual void a103();
    virtual void a110(); virtual void a111(); virtual void a112(); virtual void a113();
    virtual void a200(); virtual void a201(); virtual void a202(); virtual void a203();
    virtual void a210(); virtual void a211(); virtual void a212(); virtual void a213();
    virtual void a300(); virtual void a301(); virtual void a302(); virtual void a303();
    virtual void a310(); virtual void a311(); virtual void a312(); virtual void a313();
    virtual void vfn_0x80(); virtual void vfn_0x84(); virtual void vfn_0x88(); virtual void vfn_0x8c();
    virtual void vfn_0x90(); virtual void vfn_0x94(); virtual void vfn_0x98(); virtual void vfn_0x9c();
    virtual void vfn_0xa0(); virtual void vfn_0xa4(); virtual void vfn_0xa8(); virtual void vfn_0xac();
    virtual void vfn_0xb0(); virtual void vfn_0xb4(); virtual void vfn_0xb8(); virtual void vfn_0xbc();
    virtual void vfn_0xc0(); virtual void vfn_0xc4(); virtual void vfn_0xc8(); virtual void vfn_0xcc();
    virtual void vfn_0xd0(); virtual void vfn_0xd4(); virtual void vfn_0xd8(); virtual void vfn_0xdc();
    virtual void c0();
    virtual bool Enabled(); };
extern S705a_00705E90* DAT_00b43d68_00705E90;
struct C705_00705E90 {
    char pad_u1[0x1c]; S705m_00705E90* m1c; char pad_0x20[0x17c - 0x20];
    std::map<int, M705_00705E90> m17c;
    V705_00705E90* Find(int x, int z, std::list<int> ids);
};
#pragma code_seg(".text$00705E90")
V705_00705E90* C705_00705E90::Find(int x, int z, std::list<int> ids)
{
    V705_00705E90* result = 0;
    if (m1c->Enabled())
    {
        V705_00705E90 best; best.n = 0;
        for (std::list<int>::iterator i = ids.begin(); i != ids.end(); ++i)
        {
            int id = *i;
            std::map<int, M705_00705E90>::iterator it = m17c.find(id);
            if (it != m17c.end())
            {
                M705_00705E90& m = it->second;
                int s = DAT_00b43d68_00705E90->Get(id)->Get()->Shift();
                K705_00705E90 k;
                k.x = x >> s;
                k.z = z >> s;
                N705_00705E90* n = m.find(k);
                if (n != m.hdr)
                {
                    V705_00705E90 *v = &n->v;
                    if (v->n > best.n)
                    {
                        best.n = v->n;
                        result = v;
                    }
                }
            }
        }
    }
    return result;
}
#pragma code_seg()
