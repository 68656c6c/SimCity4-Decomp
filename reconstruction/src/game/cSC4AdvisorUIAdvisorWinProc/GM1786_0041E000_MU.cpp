#include <list>
#include <set>
struct Adv_0041E000 {
    virtual void vfn_0x00(); virtual void AddRef(); virtual void Release();
    virtual void vfn_0x0c(); virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18();
    virtual void vfn_0x1c(); virtual void vfn_0x20(); virtual void vfn_0x24(); virtual void vfn_0x28();
    virtual void vfn_0x2c(); virtual void vfn_0x30(); virtual void vfn_0x34();
    virtual void SetMood(unsigned __int64 v);
    virtual char HasMood(int);
};
struct RP41_0041E000 {
    Adv_0041E000 *p;
    RP41_0041E000(Adv_0041E000 *a) : p(a) { if (p) p->AddRef(); }
    RP41_0041E000(const RP41_0041E000 &o) : p(o.p) { if (p) p->AddRef(); }
    ~RP41_0041E000() { if (p) p->Release(); }
};
typedef std::set<Adv_0041E000 *> Tree41_0041E000;
namespace _STL { template<> void _Rb_tree<Adv_0041E000 *, Adv_0041E000 *, _Identity<Adv_0041E000 *>, less<Adv_0041E000 *>, allocator<Adv_0041E000 *> >::_M_erase(_Rb_tree_node<Adv_0041E000 *> *); }
struct Src41_0041E000 {
    virtual void vfn_0x00(); virtual void vfn_0x04(); virtual void vfn_0x08(); virtual void vfn_0x0c();
    virtual void vfn_0x10(); virtual void vfn_0x14(); virtual void vfn_0x18(); virtual void vfn_0x1c();
    virtual void vfn_0x20(); virtual void vfn_0x24();
    virtual const Tree41_0041E000 *GetMessages(); };
struct Win41_0041E000 {
    char pad_u1[0x60];
    std::list<RP41_0041E000> list;
    Tree41_0041E000 tree;
    void F0041DF90_0041E000();
    void GetMessageList(Src41_0041E000 *src);
};
#pragma code_seg(".text$0041E000")
void Win41_0041E000::GetMessageList(Src41_0041E000 *src)
{
    std::list<RP41_0041E000>::iterator e = list.end();
    for (std::list<RP41_0041E000>::iterator it = list.begin(); it != e; ++it)
    {
        Adv_0041E000 *a = (*it).p;
        if (!a->HasMood(2))
            a->SetMood(0x20);
    }
    tree.clear();
    tree = *src->GetMessages();
    list.clear();
    for (Tree41_0041E000::reverse_iterator r = tree.rbegin(); r != tree.rend(); ++r)
        list.push_back(*r);
    F0041DF90_0041E000();
}
#pragma code_seg()
