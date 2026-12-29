//@@block 00711A70
struct UV_711A_00711A70 { unsigned* b; unsigned* e; unsigned* cap; };
char FUN_005ff510_00711A70(void*, unsigned, UV_711A_00711A70*);
void FUN_0090cf63_00711A70(void*);
struct PP_711A_00711A70 { virtual void vfn_0x0(); virtual void vfn_0x4(); virtual void vfn_0x8(); virtual void* vfn_0xc(); };
struct TN_711A_00711A70 { int c; TN_711A_00711A70* parent; TN_711A_00711A70* left; TN_711A_00711A70* right; unsigned key; unsigned val; };
struct It_711A_00711A70 { TN_711A_00711A70* p; It_711A_00711A70() {} };
struct Map_711A_00711A70 { TN_711A_00711A70* head; int a[6]; It_711A_00711A70 find(const unsigned&); };
struct cSC4TrafficSimulator_00711A70 { char p[0x70]; Map_711A_00711A70* b; Map_711A_00711A70* e; unsigned GetConnectedOccupantCount(PP_711A_00711A70* p, unsigned key); };
#pragma code_seg(".text$00711A70")
unsigned cSC4TrafficSimulator_00711A70::GetConnectedOccupantCount(PP_711A_00711A70* p, unsigned key)
{
    UV_711A_00711A70 ids;
    ids.b = 0;
    ids.e = 0;
    ids.cap = 0;
    if (!FUN_005ff510_00711A70(p->vfn_0xc(), 0x2a4f9c74, &ids))
    {
        if (!ids.b)
        {
            return 0;
        }
        FUN_0090cf63_00711A70(ids.b);
        return 0;
    }
    int n = ids.e - ids.b;
    {
        unsigned best = 0;
        int i = 0;
        if (i < n)
        {
            do
            {
                if (ids.b[i] < (unsigned)(e - b))
                {
                    unsigned* c_26 = *(unsigned* volatile*)&b;
                    Map_711A_00711A70* m = &((Map_711A_00711A70*)c_26)[ids.b[i]];
                    {
                        It_711A_00711A70 it = m->find(key);
                        if (it.p != m->head && it.p->val > best)
                        {
                            best = it.p->val;
                        }
                    }
                }
                i++;
            }
            while (i < n);
        }
        if (ids.b)
        {
            FUN_0090cf63_00711A70(ids.b);
        }
        return best;
    }
}
#pragma code_seg()



