//@@block 00660130
#include <hash_map>
















































































































struct LC660_00660130;
struct Own660_00660130 {
    char pad_0xad[0x14];
    std::hash_map<unsigned long, unsigned long> m14;
    std::hash_map<unsigned long, LC660_00660130 *> m28;
    void F(unsigned long key, unsigned long val);
};
#pragma code_seg(".text$00660130")
void Own660_00660130::F(unsigned long key, unsigned long val)
{
    m14[key] = val;
    std::hash_map<unsigned long, LC660_00660130 *>::iterator it = m28.find(key);
    if (it != m28.end())
        m28.erase(it);
}
#pragma code_seg()

































