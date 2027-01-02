#include <hash_map>
#include <list>
struct G195B_0080A4D0_0080A4D0 { char unknown_0x00[8]; char flag; char unknown_0x09[0x1b]; int size; };
struct G195H_0080A4D0_0080A4D0 { size_t operator()(unsigned long k) const { return k >> 2; } };
typedef std::hash_map<unsigned long, G195B_0080A4D0_0080A4D0 *, G195H_0080A4D0_0080A4D0> G195HM_0080A4D0_0080A4D0;
struct G195T_0080A4D0_0080A4D0 {
    char unknown_0x00[0x28];
    G195HM_0080A4D0_0080A4D0 map;
    char unknown_0x3c[0x50 - 0x28 - sizeof(G195HM_0080A4D0_0080A4D0)];
    std::list<G195B_0080A4D0_0080A4D0 *> free;
    int c54, c58, c5c, c60;
    void Upd_0080A0A0_0080A4D0();
    void FreeBinding(unsigned long key);
};
#pragma code_seg(".text$0080A4D0")
void G195T_0080A4D0_0080A4D0::FreeBinding(unsigned long key)
{
    G195HM_0080A4D0_0080A4D0::const_iterator it = map.find(key);
    if (it != map.end())
    {
        G195B_0080A4D0_0080A4D0 *b = (*it).second;
        c58 -= b->size;
        c54 += b->size;
        --c5c;
        ++c60;
        b->flag = 0;
        free.push_front(b);
        Upd_0080A0A0_0080A4D0();
    }
}
#pragma code_seg()




