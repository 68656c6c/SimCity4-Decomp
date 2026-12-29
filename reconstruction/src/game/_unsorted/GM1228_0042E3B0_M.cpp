//@@block 0042E3B0
// d26 draft batch: 0x42E3B0-0x4302E0
struct d26Rf { virtual void f0(); virtual void AddRef(); virtual void Release(); };

#pragma code_seg(".text$0042E3B0")
d26Rf **d26BCopy_42E3B0(d26Rf **first, d26Rf **last, d26Rf **dst)
{
    int n = last - first;
    d26Rf **p = last;
    if (n > 0)
    {
        last = (d26Rf **)n;
        do
        {
            p--;
            dst--;
            if (p != dst)
            {
                d26Rf *a = *p;
                d26Rf *b = *dst;
                d26Rf *c_12 = b;
                if (a != c_12)
                {
                    if (a)
                    {
                        a->AddRef();
                    }
                    *dst = a;
                    if (c_12)
                    {
                        c_12->Release();
                    }
                }
            }
            last = (d26Rf **)((int)last + -1);
        }
        while (last != 0);
        return dst;
    }
    else
    {
        return dst;
    }
}
#pragma code_seg()




