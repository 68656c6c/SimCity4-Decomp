//@@block 0060D820
#include <hash_map>
typedef char (*CbD820)(int, int, int, int);
typedef std::hash_map<unsigned short, int> MD820_0060D820;
struct GD820_0060D820 { char pad_0xad[0xc]; MD820_0060D820 t; char Iter(CbD820 cb_0060D820, int arg); };
#pragma code_seg(".text$0060D820")
char GD820_0060D820::Iter(CbD820 cb_0060D820, int arg)
{
    char r = 1;
    MD820_0060D820::iterator it = t.begin();
    while (r && it != t.end())
    {
        unsigned short k = (*it).first;
        r = cb_0060D820(k >> 8, k & 0xff, (*it).second, arg);
        ++it;
    }
    return r;
}
#pragma code_seg()

// submitted: r1-a; model claude-fable-5-2
