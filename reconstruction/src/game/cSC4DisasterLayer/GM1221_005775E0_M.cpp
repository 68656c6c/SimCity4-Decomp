//@@block 005775E0
struct G166M_Rec_005775E0 { void *key; unsigned a, b; int c, d; };
struct G166M_Pri_005775E0 { void Proc_00577540(G166M_Rec_005775E0 *r); };
#include <vector>
struct G166M_Sec_005775E0 {
    char pad_0xad[0xc4];
    std::vector<G166M_Rec_005775E0> vec;
    bool GetMostRecentDisasterLocation(void *key, unsigned *o1, unsigned *o2);
};
#pragma code_seg(".text$005775E0")
bool G166M_Sec_005775E0::GetMostRecentDisasterLocation(void *key, unsigned *o1, unsigned *o2)
{
    int n = (int)vec.size();
    if (n == 0)
    {
        return false;
    }
    int i = n - 1;
    if (key)
    {
        if (i >= 0)
        {
            G166M_Rec_005775E0 *p = &vec[i];
            do
            {
                if (p->key == key)
                {
                    break;
                }
                i--;
                p--;
            } while (i >= 0);
        }
        if (i < 0)
        {
            return false;
        }
    }
    G166M_Rec_005775E0 *r = &vec[i];
    ((G166M_Pri_005775E0 *)((char *)this - 8))->Proc_00577540(r);
    if (o1)
    {
        *o1 = r->a;
    }
    if (o2)
    {
        *o2 = r->b;
    }
    return true;
}
#pragma code_seg()



