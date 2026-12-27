#include <string>
#include <utility>
#include <vector>
struct tIDPair_0058B580
{
    unsigned long first, second;
    tIDPair_0058B580(unsigned long a, unsigned long b) : first(a), second(b) {}
};
struct tEffectBinding_0058B580
{
    std::string name;
    tIDPair_0058B580 ids_0058B580;
    tEffectBinding_0058B580(const std::string &n, const tIDPair_0058B580 &i) : name(n), ids_0058B580(i) {}
};
class cSC4EffectsCollection_0058B580
{
public:
    void AddEffectBinding(const char *name, unsigned long first, unsigned long second);

private:
    char pad_0x00[0xf0];
    std::vector<tEffectBinding_0058B580> effectBindings; // +0xf0, push_back 0x0058AD50
};
#pragma code_seg(".text$0058B580")
// Slot 20 of vtable 00A9F040. The two ids_0058B580 are one member of the element: 0058A4C0 copies them as one, and 005900A0 uses them
// as the key of a map.
void cSC4EffectsCollection_0058B580::AddEffectBinding(const char *name, unsigned long first, unsigned long second)
{
    effectBindings.push_back(tEffectBinding_0058B580(std::string(name), tIDPair_0058B580(first, second)));
}
#pragma code_seg()
// submitted: noratheexplora; model Claude Opus 5.6
