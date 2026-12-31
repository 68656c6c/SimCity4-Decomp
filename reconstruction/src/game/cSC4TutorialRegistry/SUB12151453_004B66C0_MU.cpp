#include <string>
namespace _STL { template <> struct _OKToMemCpy<char, char> { typedef __false_type _Type; static _Type _Ret() { return _Type(); } }; }
#include <set>
#include <list>
#include "cRZString.h"
bool operator<(const cRZString &a, const cRZString &b);
struct K4B_Map_4B66C0_004B66C0 {
    std::set<cRZString> names;
    void GetNames(std::list<cRZString> *out);
};
#pragma code_seg(".text$004B66C0")
void K4B_Map_4B66C0_004B66C0::GetNames(std::list<cRZString> *out)
{
    std::set<cRZString>::iterator it = names.begin();
    while (it != names.end())
        out->push_back(*it++);
}
#pragma code_seg()
// submitted: ploppable-llama; model claude-opus-5-5
