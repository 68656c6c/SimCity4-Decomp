#include <hash_map>
struct S { int a, b, c, d; };
struct V_00809B00 { int a; S *s; };
typedef std::hash_map<unsigned, V_00809B00> HM_00809B00;
struct C { char unknown_0x00[0x3c]; HM_00809B00 m; char unknown_0x50[0x70 - 0x3c - sizeof(HM_00809B00)]; int cur; void SetResGroup(int v); };
#pragma code_seg(".text$00809B00")
void C::SetResGroup(int v)
{
    if (cur != v)
    {
        while (!m.empty())
        {
            HM_00809B00::iterator it = m.begin();
            it->second.s->d = 0;
            m.erase(it);
        }
    }
    cur = v;
}
#pragma code_seg()
